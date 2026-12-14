/*
 *		Copyright (C) 2013-2015, 2019 by the Konclude Developer Team.
 *
 *		This file is part of the reasoning system Konclude.
 *		For details and support, see <http://konclude.com/>.
 *
 *		Konclude is free software: you can redistribute it and/or modify
 *		it under the terms of version 3 of the GNU Lesser General Public
 *		License (LGPLv3) as published by the Free Software Foundation.
 *
 *		Konclude is distributed in the hope that it will be useful,
 *		but WITHOUT ANY WARRANTY; without even the implied warranty of
 *		MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 *		GNU (Lesser) General Public License for more details.
 *
 *		You should have received a copy of the GNU (Lesser) General Public
 *		License along with Konclude. If not, see <http://www.gnu.org/licenses/>.
 *
 */

#include "CConformanceOWLXMLResultWriter.h"

#include <QFile>
#include <QMap>


namespace Konclude {

	namespace Test {

		namespace Conformance {


			CConformanceOWLXMLResultWriter::CConformanceOWLXMLResultWriter() {
			}


			CConformanceOWLXMLResultWriter::~CConformanceOWLXMLResultWriter() {
			}


			bool CConformanceOWLXMLResultWriter::writeResults(const QString& filePath, const CConformanceRunInfo& runInfo, const QList<CConformanceTestResult>& results) {
				QFile file(filePath);
				if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
					LOG(ERROR, getLogDomain(), logTr("Cannot write result ontology '%1'.").arg(filePath), this);
					return false;
				}

				// Each run has its own ontology and individual IRIs, so that the results of
				// several runs can be loaded (and compared) together.
				QString runName = runInfo.mStartTime.toUTC().toString("yyyyMMdd'T'HHmmsszzz'Z'");
				QString ontologyIRI = QString("http://konclude.test/results/%1").arg(runName);

				QTextStream stream(&file);
				stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
				stream << "<Ontology xmlns=\"http://www.w3.org/2002/07/owl#\"\n";
				stream << "          ontologyIRI=\"" << ontologyIRI << "\">\n";
				stream << "  <Prefix name=\"kt\" IRI=\"http://konclude.test/vocabulary#\"/>\n";
				stream << "  <Prefix name=\"res\" IRI=\"" << ontologyIRI << "#\"/>\n";
				writeImports(stream, results);

				QString runIRI = QString("res:run");
				writeRun(stream, runIRI, runInfo);
				int resultIndex = 0;
				for (const CConformanceTestResult& result : results) {
					writeResult(stream, result, runIRI, resultIndex++);
				}
				stream << "</Ontology>\n";
				file.close();
				return true;
			}


			void CConformanceOWLXMLResultWriter::writeImports(QTextStream& stream, const QList<CConformanceTestResult>& results) {
				QStringList imports;
				imports << QString("http://konclude.test/vocabulary") << QString("http://konclude.test/known-issues");
				QStringList controlOntologyIRIs;
				bool systemConfigUsed = false;
				for (const CConformanceTestResult& result : results) {
					if (!result.mControlOntologyIRI.isEmpty() && !controlOntologyIRIs.contains(result.mControlOntologyIRI)) {
						controlOntologyIRIs.append(result.mControlOntologyIRI);
					}
					systemConfigUsed |= !result.mSystemConfigId.isEmpty();
				}
				if (systemConfigUsed) {
					imports << QString("http://konclude.test/system-configs");
				}
				controlOntologyIRIs.sort();
				imports << controlOntologyIRIs;
				for (const QString& importIRI : imports) {
					stream << "  <Import>" << importIRI.toHtmlEscaped() << "</Import>\n";
				}
			}


			void CConformanceOWLXMLResultWriter::writeRun(QTextStream& stream, const QString& runIRI, const CConformanceRunInfo& runInfo) {
				stream << "  <ClassAssertion><Class abbreviatedIRI=\"kt:ConformanceRun\"/>";
				writeIndividual(stream, runIRI);
				stream << "</ClassAssertion>\n";
				writeTypedLiteralAssertion(stream, "kt:startTime", runIRI, runInfo.mStartTime.toUTC().toString(Qt::ISODate), "http://www.w3.org/2001/XMLSchema#dateTime");
				if (!runInfo.mReasonerVersion.isEmpty()) {
					writeLiteralAssertion(stream, "kt:reasonerVersion", runIRI, runInfo.mReasonerVersion);
				}
				if (!runInfo.mInputDirectory.isEmpty()) {
					writeLiteralAssertion(stream, "kt:inputDirectory", runIRI, runInfo.mInputDirectory);
				}
			}


			void CConformanceOWLXMLResultWriter::writeResult(QTextStream& stream, const CConformanceTestResult& result, const QString& runIRI, int resultIndex) {
				QString resultIRI = QString("res:r-%1").arg(resultIndex, 4, 10, QChar('0'));
				// The outcome is the class of the result.
				stream << "  <ClassAssertion><Class abbreviatedIRI=\"" << CConformanceOutcome::typeToResultClassName(result.mOutcome) << "\"/>";
				writeIndividual(stream, resultIRI);
				stream << "</ClassAssertion>\n";
				writeObjectPropertyAssertion(stream, "kt:partOfRun", resultIRI, runIRI);
				writeObjectPropertyAssertion(stream, "kt:resultOf", resultIRI, result.mId);
				if (!result.mSuiteId.isEmpty()) {
					writeObjectPropertyAssertion(stream, "kt:suite", resultIRI, result.mSuiteId);
				}
				if (!result.mInterface.isEmpty()) {
					// The channel names are the kt:Channel individuals of the vocabulary.
					writeObjectPropertyAssertion(stream, "kt:onChannel", resultIRI, QString("kt:%1").arg(result.mInterface));
				}
				if (result.mRunConfigId.startsWith("kt:")) {
					// Only declared run configurations; the runner's built-in one has no individual.
					writeObjectPropertyAssertion(stream, "kt:underRunConfig", resultIRI, result.mRunConfigId);
				}
				if (!result.mSystemConfigId.isEmpty()) {
					writeObjectPropertyAssertion(stream, "kt:underSystemConfig", resultIRI, result.mSystemConfigId);
				}
				if (!result.mSystemConfigPath.isEmpty()) {
					writeLiteralAssertion(stream, "kt:systemConfigFile", resultIRI, result.mSystemConfigPath);
				}
				writeTypedLiteralAssertion(stream, "kt:durationMs", resultIRI, QString::number(qMax<qint64>(result.mDurationMs, 0)), "http://www.w3.org/2001/XMLSchema#nonNegativeInteger");
				QString expectedText = CConformanceTask::verdictToString(result.mTask, result.mExpectedVerdict);
				if (!expectedText.isEmpty()) {
					writeLiteralAssertion(stream, "kt:expected", resultIRI, expectedText);
				}
				QString actualText = CConformanceTask::verdictToString(result.mTask, result.mActualVerdict);
				if (!actualText.isEmpty()) {
					writeLiteralAssertion(stream, "kt:actual", resultIRI, actualText);
				}
				if (!result.mExplanation.isEmpty()) {
					writeLiteralAssertion(stream, "kt:explanation", resultIRI, result.mExplanation);
				}
				for (const QString& observedStatistic : result.mObservedStatistics) {
					writeLiteralAssertion(stream, "kt:observedStatistic", resultIRI, observedStatistic);
				}
				for (const QString& knownIssueId : result.mKnownIssueIds) {
					// Type and description of the issue come from the imported known issues.
					writeObjectPropertyAssertion(stream, "kt:knownIssue", resultIRI, knownIssueId);
				}
				if (!result.mOutputLogFile.isEmpty()) {
					// Path of the file containing the raw output of the executed Konclude
					// run for this test (a 'test-outputs' folder next to the output file).
					writeLiteralAssertion(stream, "kt:outputFile", resultIRI, result.mOutputLogFile);
				}
				if (!result.mResponseFile.isEmpty()) {
					// Path of the answer file: the '-o' response of a file channel or the
					// body of the HTTP response of a live channel.
					writeLiteralAssertion(stream, "kt:responseFile", resultIRI, result.mResponseFile);
				}
			}


			void CConformanceOWLXMLResultWriter::writeIndividual(QTextStream& stream, const QString& individualIRI) {
				bool abbreviated = individualIRI.contains(':') && !individualIRI.contains("://");
				if (abbreviated) {
					stream << "<NamedIndividual abbreviatedIRI=\"" << individualIRI.toHtmlEscaped() << "\"/>";
				} else {
					stream << "<NamedIndividual IRI=\"" << individualIRI.toHtmlEscaped() << "\"/>";
				}
			}


			void CConformanceOWLXMLResultWriter::writeObjectPropertyAssertion(QTextStream& stream, const QString& objectPropertyIRI, const QString& subjectIRI, const QString& objectIRI) {
				stream << "  <ObjectPropertyAssertion><ObjectProperty abbreviatedIRI=\"" << objectPropertyIRI << "\"/>";
				writeIndividual(stream, subjectIRI);
				writeIndividual(stream, objectIRI);
				stream << "</ObjectPropertyAssertion>\n";
			}


			void CConformanceOWLXMLResultWriter::writeLiteralAssertion(QTextStream& stream, const QString& dataPropertyIRI, const QString& subjectIRI, const QString& value) {
				stream << "  <DataPropertyAssertion><DataProperty abbreviatedIRI=\"" << dataPropertyIRI << "\"/>";
				writeIndividual(stream, subjectIRI);
				stream << "<Literal>" << value.toHtmlEscaped() << "</Literal></DataPropertyAssertion>\n";
			}


			void CConformanceOWLXMLResultWriter::writeTypedLiteralAssertion(QTextStream& stream, const QString& dataPropertyIRI, const QString& subjectIRI, const QString& value, const QString& datatypeIRI) {
				stream << "  <DataPropertyAssertion><DataProperty abbreviatedIRI=\"" << dataPropertyIRI << "\"/>";
				writeIndividual(stream, subjectIRI);
				stream << "<Literal datatypeIRI=\"" << datatypeIRI << "\">" << value.toHtmlEscaped() << "</Literal></DataPropertyAssertion>\n";
			}


		}; // end namespace Conformance

	}; // end namespace Test

}; // end namespace Konclude
