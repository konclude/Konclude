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

#include "CConformanceRunner.h"

#include <QScopedPointer>
#include <QThread>
#include <QSet>
#include <QTemporaryDir>
#include <QUrl>
#include <QXmlStreamReader>

#include "CConformanceTaskHandler.h"
#include "CConformanceTaskHandlerFactory.h"
#include "CConformanceStatisticsTaskHandler.h"
#include "CConformanceResultWriter.h"
#include "CConformanceResultWriterFactory.h"
#include "CConformanceRunInfo.h"

#include "CKoncludeInfo.h"


namespace Konclude {

	namespace Test {

		namespace Conformance {


			CConformanceRunner::CConformanceRunner()
					: CLogIdentifier("::Konclude::Test::ConformanceRunner", this),
					  mJobCount(1), mRepeatCount(1), mTimeoutSeconds(60), mProgressIntervalSeconds(3) {
			}


			CConformanceRunner::~CConformanceRunner() {
			}


			void CConformanceRunner::setInputDirectory(const QString& dir) { mInputDirectory = dir; }
			void CConformanceRunner::setOutputFile(const QString& file) { mOutputFile = file; }
			void CConformanceRunner::setBinaryFile(const QString& file) { mBinaryFile = file; }
			void CConformanceRunner::setKnownIssuesFile(const QString& file) { mKnownIssuesFile = file; }
			void CConformanceRunner::setConfigFile(const QString& file) { mConfigFile = file; }
			void CConformanceRunner::setJobCount(qint64 jobs) { mJobCount = jobs > 0 ? jobs : 1; }
			void CConformanceRunner::setRepeatCount(qint64 repeat) { mRepeatCount = repeat > 0 ? repeat : 1; }
			void CConformanceRunner::setTimeoutSeconds(qint64 seconds) { mTimeoutSeconds = seconds > 0 ? seconds : 60; }
			void CConformanceRunner::setProgressIntervalSeconds(qint64 seconds) { mProgressIntervalSeconds = seconds >= 0 ? seconds : 0; }


			QString CConformanceRunner::resolveBinaryFile() {
				if (!mBinaryFile.isEmpty()) {
					return mBinaryFile;
				}
				// Default: the currently running binary itself.
				QString applicationFile = QCoreApplication::applicationFilePath();
				if (!applicationFile.isEmpty()) {
					return applicationFile;
				}
				return QString("Konclude");
			}


			QStringList CConformanceRunner::discoverControlOntologies() {
				QStringList controlFiles;
				QDir baseDir(mInputDirectory);
				if (!baseDir.exists()) {
					LOG(ERROR, getLogDomain(), logTr("Conformance input directory '%1' does not exist.").arg(mInputDirectory), this);
					return controlFiles;
				}

				QStringList pendingDirectories;
				pendingDirectories.append(baseDir.absolutePath());
				while (!pendingDirectories.isEmpty()) {
					QDir directory(pendingDirectories.takeFirst());

					QStringList nameFilters;
					nameFilters << "*.kt.owl.xml";
					QFileInfoList fileInfos = directory.entryInfoList(nameFilters, QDir::Files, QDir::Name);
					for (const QFileInfo& fileInfo : fileInfos) {
						controlFiles.append(fileInfo.absoluteFilePath());
					}

					QFileInfoList subDirectories = directory.entryInfoList(QDir::Dirs | QDir::NoDotAndDotDot, QDir::Name);
					for (const QFileInfo& subDirectory : subDirectories) {
						pendingDirectories.append(subDirectory.absoluteFilePath());
					}
				}

				controlFiles.sort();
				return controlFiles;
			}


			QString CConformanceRunner::elementIRI(const QDomElement& element) {
				if (element.isNull()) {
					return QString();
				}
				QString abbreviatedIRI = element.attribute("abbreviatedIRI");
				if (!abbreviatedIRI.isEmpty()) {
					return abbreviatedIRI;
				}
				return element.attribute("IRI");
			}


			CConformanceTestCase& CConformanceRunner::testCaseFor(QHash<QString, CConformanceTestCase>& caseById, const QString& id, const QString& controlFile, const QString& suiteId) {
				if (!caseById.contains(id)) {
					CConformanceTestCase testCase;
					testCase.mId = id;
					testCase.mControlFile = controlFile;
					testCase.mSuiteId = suiteId;
					caseById.insert(id, testCase);
				}
				return caseById[id];
			}


			void CConformanceRunner::appendUnique(QStringList& values, const QString& value) {
				if (!values.contains(value)) {
					values.append(value);
				}
			}

			void CConformanceRunner::parseControlOntology(const QString& filePath) {
				QFile file(filePath);
				if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
					LOG(ERROR, getLogDomain(), logTr("Cannot open control ontology '%1'.").arg(filePath), this);
					return;
				}

				QDomDocument document;
				QString errorMessage;
				int errorLine = 0;
				int errorColumn = 0;
				if (!document.setContent(&file, &errorMessage, &errorLine, &errorColumn)) {
					file.close();
					LOG(ERROR, getLogDomain(), logTr("Cannot parse control ontology '%1' (%2 at line %3).").arg(filePath).arg(errorMessage).arg(errorLine), this);
					return;
				}
				file.close();

				// The directory of the control ontology relative to the input root is
				// the suite "folder"; the ontology may name the suite explicitly.
				QDir inputDirectory(QFileInfo(mInputDirectory).absoluteFilePath());
				QString relativeDirectory = QDir::cleanPath(inputDirectory.relativeFilePath(QFileInfo(filePath).absolutePath()));
				if (relativeDirectory == ".") {
					relativeDirectory = QString();
				}

				QDir caseDirectory = QFileInfo(filePath).absoluteDir();
				QDomElement root = document.documentElement();

				// The system configurations come from the imported ontologies (or from the
				// control ontology itself), so they are known before the assignments are read.
				loadImportedOntologies(root, filePath);
				parseSystemConfigDeclarations(root, filePath);

				QString suiteId;
				parseSuiteDeclaration(root, filePath, relativeDirectory, suiteId);
				parseRunConfigDeclarations(root);

				QHash<QString, QMap<qint64, QString> > responsesByTest;
				QSet<QString> responseIds;
				parseExpectedResponses(root, responsesByTest, responseIds);

				QHash<QString, CConformanceTestCase> caseById;
				parseTaskClassAssertions(root, filePath, suiteId, caseById);
				parseDataPropertyAssertions(root, filePath, caseDirectory, suiteId, responseIds, caseById);
				parseObjectPropertyAssertions(root, filePath, suiteId, caseById);

				QString controlOntologyIRI = root.attribute("ontologyIRI");
				for (CConformanceTestCase& testCase : caseById) {
					testCase.mControlOntologyIRI = controlOntologyIRI;
					if (responsesByTest.contains(testCase.mId)) {
						// The ordered answers of a request with several responses.
						QMap<qint64, QString> responses = responsesByTest.value(testCase.mId);
						if (!testCase.mExpectedResultTexts.isEmpty()) {
							testCase.mInvalidReason = QString("it declares kt:expectedResult and kt:expectedResponse");
						} else if (responses.firstKey() != 1 || responses.lastKey() != responses.count()) {
							testCase.mInvalidReason = QString("the kt:responseIndex values of its responses are not 1..%1").arg(responses.count());
						}
						testCase.mExpectedResultTexts = responses.values();
					}
					QStringList invalidCandidateIds;
					invalidCandidateIds << testCase.mId << testCase.mSuiteId;
					for (const QString& subjectId : invalidCandidateIds) {
						if (testCase.mInvalidReason.isEmpty() && mInvalidSubjects.contains(subjectId)) {
							testCase.mInvalidReason = mInvalidSubjects.value(subjectId);
						}
					}
					if (finalizeTestCase(testCase)) {
						for (const QString& issueId : mKnownIssuesByTest.value(testCase.mId)) {
							appendUnique(testCase.mKnownIssueIds, issueId);
						}
						if (!testCase.mKnownIssueIds.isEmpty()) {
							testCase.mKnownFailure = true;
						}
						mTestCases.append(testCase);
					} else {
						LOG(INFO, getLogDomain(), logTr("Skipping incomplete or unsupported test '%1' in '%2'.").arg(testCase.mId).arg(filePath), this);
					}
				}
			}


			void CConformanceRunner::parseSuiteDeclaration(const QDomElement& root, const QString& filePath, const QString& relativeDirectory, QString& suiteId) {
				QString directoryPart = relativeDirectory.isEmpty() ? QString("root") : relativeDirectory;
				QString derivedSuiteId = QString("kt:suite-%1").arg(sanitizeFileName(directoryPart));

				// ClassAssertion(kt:TestSuite, kt:suite-...) declares the suite of this file.
				QString declaredSuiteId;
				QDomNodeList classAssertions = root.elementsByTagName("ClassAssertion");
				for (int i = 0; i < classAssertions.count(); ++i) {
					QDomElement assertion = classAssertions.at(i).toElement();
					QString className = elementIRI(assertion.firstChildElement("Class"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					if (individualName.isEmpty() || QString::compare(CConformanceTask::localName(className), "TestSuite", Qt::CaseInsensitive) != 0) {
						continue;
					}
					if (!declaredSuiteId.isEmpty() && declaredSuiteId != individualName) {
						LOG(WARN, getLogDomain(), logTr("Control ontology '%1' declares more than one suite; using '%2'.").arg(filePath).arg(declaredSuiteId), this);
						continue;
					}
					declaredSuiteId = individualName;
				}
				suiteId = declaredSuiteId.isEmpty() ? derivedSuiteId : declaredSuiteId;

				// Suite metadata: kt:suiteName and kt:suiteDirectory.
				QString suiteName;
				QString suiteDescription;
				QString declaredDirectory;
				QDomNodeList dataAssertions = root.elementsByTagName("DataPropertyAssertion");
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					QString propertyName = elementIRI(assertion.firstChildElement("DataProperty"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					QDomElement literal = assertion.firstChildElement("Literal");
					if (individualName != suiteId || literal.isNull()) {
						continue;
					}
					QString value = literal.text().trimmed();
					if (propertyName.endsWith("suiteName")) {
						suiteName = value;
					} else if (propertyName.endsWith("suiteDirectory")) {
						declaredDirectory = QDir::cleanPath(value);
					} else if (propertyName.endsWith("description")) {
						// What the suite covers, as a data literal (not as a comment).
						suiteDescription = value;
					}
				}

				if (!declaredDirectory.isEmpty() && declaredDirectory != QDir::cleanPath(directoryPart)) {
					LOG(WARN, getLogDomain(), logTr("Suite '%1' declares directory '%2' but its control ontology is in '%3'; using the file location.").arg(suiteId).arg(declaredDirectory).arg(directoryPart), this);
				}

				CConformanceTestSuite suite = mSuites.value(suiteId);
				suite.mId = suiteId;
				suite.mDirectory = directoryPart;
				if (!suiteName.isEmpty()) {
					suite.mName = suiteName;
				}
				suite.mDescription = suiteDescription;
				if (suite.mName.isEmpty()) {
					suite.mName = directoryPart;
				}
				mSuites.insert(suiteId, suite);
				mSuiteIdByDirectory.insert(directoryPart, suiteId);
			}

			void CConformanceRunner::parseRunConfigDeclarations(const QDomElement& root) {
				// ClassAssertion(kt:RunConfig, kt:run-...) declares an execution configuration.
				QDomNodeList classAssertions = root.elementsByTagName("ClassAssertion");
				for (int i = 0; i < classAssertions.count(); ++i) {
					QDomElement assertion = classAssertions.at(i).toElement();
					QString className = elementIRI(assertion.firstChildElement("Class"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					if (individualName.isEmpty() || QString::compare(CConformanceTask::localName(className), "RunConfig", Qt::CaseInsensitive) != 0) {
						continue;
					}
					CConformanceRunConfig runConfig = mRunConfigs.value(individualName);
					runConfig.mId = individualName;
					mRunConfigs.insert(individualName, runConfig);
				}

				// kt:timeoutSeconds / kt:repeatCount / kt:runConfigName on those individuals.
				QDomNodeList dataAssertions = root.elementsByTagName("DataPropertyAssertion");
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					QString propertyName = elementIRI(assertion.firstChildElement("DataProperty"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					QDomElement literal = assertion.firstChildElement("Literal");
					if (individualName.isEmpty() || literal.isNull() || !mRunConfigs.contains(individualName)) {
						continue;
					}

					CConformanceRunConfig runConfig = mRunConfigs.value(individualName);
					QString value = literal.text().trimmed();
					if (propertyName.endsWith("timeoutSeconds")) {
						runConfig.mTimeoutSeconds = value.toLongLong();
					} else if (propertyName.endsWith("repeatCount")) {
						runConfig.mRepeatCount = value.toLongLong();
					} else if (propertyName.endsWith("runConfigName")) {
						runConfig.mName = value;
					}
					mRunConfigs.insert(individualName, runConfig);
				}
			}

			void CConformanceRunner::parseTaskClassAssertions(const QDomElement& root, const QString& filePath, const QString& suiteId, QHash<QString, CConformanceTestCase>& caseById) {
				// ClassAssertion(kt:ConsistencyTest, individual) and the sibling classes
				// declare the task kind of a test individual; kt:FlakyTest marks a flaky test.
				QDomNodeList classAssertions = root.elementsByTagName("ClassAssertion");
				for (int i = 0; i < classAssertions.count(); ++i) {
					QDomElement assertion = classAssertions.at(i).toElement();
					QString className = elementIRI(assertion.firstChildElement("Class"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					if (className.isEmpty() || individualName.isEmpty()) {
						continue;
					}

					if (QString::compare(CConformanceTask::localName(className), "FlakyTest", Qt::CaseInsensitive) == 0) {
						testCaseFor(caseById, individualName, filePath, suiteId).mFlaky = true;
						continue;
					}

					CConformanceTask::TYPE taskType;
					if (!CConformanceTask::typeFromTestClassName(className, taskType)) {
						continue;
					}

					// A request class (kt:OWLlinkTest, kt:SparqlTest) says how the question is
					// asked and wins over a question class (kt:SatisfiabilityTest) of the same test.
					CConformanceTestCase& testCase = testCaseFor(caseById, individualName, filePath, suiteId);
					if (testCase.mHasTask && testCase.mTask != taskType) {
						bool knownIsRequest = CConformanceTask::typeIsRequestKind(testCase.mTask);
						bool newIsRequest = CConformanceTask::typeIsRequestKind(taskType);
						if (knownIsRequest == newIsRequest) {
							testCase.mInvalidReason = QString("it has the task classes %1 and %2").arg(CConformanceTask::typeToTestClassName(testCase.mTask)).arg(className);
						}
						if (knownIsRequest) {
							continue;
						}
					}
					testCase.mTask = taskType;
					testCase.mHasTask = true;
				}
			}


			void CConformanceRunner::parseExpectedResponses(const QDomElement& root, QHash<QString, QMap<qint64, QString> >& responsesByTest, QSet<QString>& responseIds) {
				// ObjectPropertyAssertion(kt:expectedResponse, test, response) names the
				// response individuals; their kt:responseIndex and kt:expectedResult give the
				// expected answer of each response in order.
				QHash<QString, QString> testByResponse;
				QDomNodeList objectAssertions = root.elementsByTagName("ObjectPropertyAssertion");
				for (int i = 0; i < objectAssertions.count(); ++i) {
					QDomElement assertion = objectAssertions.at(i).toElement();
					if (CConformanceTask::localName(elementIRI(assertion.firstChildElement("ObjectProperty"))) != QString("expectedResponse")) {
						continue;
					}
					QDomElement subject = assertion.firstChildElement("NamedIndividual");
					QDomElement target = subject.nextSiblingElement("NamedIndividual");
					if (!subject.isNull() && !target.isNull()) {
						testByResponse.insert(elementIRI(target), elementIRI(subject));
						responseIds.insert(elementIRI(target));
					}
				}
				if (testByResponse.isEmpty()) {
					return;
				}

				QHash<QString, qint64> indexByResponse;
				QHash<QString, QString> resultByResponse;
				QDomNodeList dataAssertions = root.elementsByTagName("DataPropertyAssertion");
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					QString responseId = elementIRI(assertion.firstChildElement("NamedIndividual"));
					QDomElement literal = assertion.firstChildElement("Literal");
					if (!testByResponse.contains(responseId) || literal.isNull()) {
						continue;
					}
					QString propertyName = CConformanceTask::localName(elementIRI(assertion.firstChildElement("DataProperty")));
					if (propertyName == QString("responseIndex")) {
						indexByResponse.insert(responseId, literal.text().trimmed().toLongLong());
					} else if (propertyName == QString("expectedResult")) {
						resultByResponse.insert(responseId, literal.text().trimmed());
					}
				}
				for (auto it = testByResponse.constBegin(); it != testByResponse.constEnd(); ++it) {
					qint64 index = indexByResponse.value(it.key(), 0);
					if (index <= 0 || !resultByResponse.contains(it.key())) {
						LOG(WARN, getLogDomain(), logTr("Response '%1' of test '%2' needs a positive kt:responseIndex and a kt:expectedResult.").arg(it.key()).arg(it.value()), this);
						mInvalidSubjects.insert(it.value(), QString("its response '%1' is incomplete").arg(it.key()));
						continue;
					}
					responsesByTest[it.value()].insert(index, resultByResponse.value(it.key()));
				}
			}


			void CConformanceRunner::parseDataPropertyAssertions(const QDomElement& root, const QString& filePath, const QDir& caseDir, const QString& suiteId, const QSet<QString>& responseIds, QHash<QString, CConformanceTestCase>& caseById) {
				// DataPropertyAssertion(kt:<name>, individual, literal) carries the test data.
				QDomNodeList dataAssertions = root.elementsByTagName("DataPropertyAssertion");
				// Statistic bounds are individuals of their own (kt:statisticName, kt:statisticMaximum, kt:statisticMinimum,
				// kt:description), they are collected first so that their description does not declare a test.
				QSet<QString> boundIds;
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					if (elementIRI(assertion.firstChildElement("DataProperty")).endsWith("statisticName")) {
						boundIds.insert(elementIRI(assertion.firstChildElement("NamedIndividual")));
					}
				}
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					QString propertyName = elementIRI(assertion.firstChildElement("DataProperty"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					QDomElement literal = assertion.firstChildElement("Literal");
					if (propertyName.isEmpty() || individualName.isEmpty() || literal.isNull()) {
						continue;
					}
					// Suite, run configuration, system configuration and response individuals
					// have their own properties.
					if (mSuites.contains(individualName) || mRunConfigs.contains(individualName) || responseIds.contains(individualName)
							|| mSystemConfigFiles.contains(CConformanceTask::localName(individualName))) {
						continue;
					}
					if (boundIds.contains(individualName)) {
						parseStatisticBoundAssertion(individualName, propertyName, literal.text().trimmed(), filePath);
						continue;
					}

					QString value = literal.text().trimmed();
					QString localPropertyName = CConformanceTask::localName(propertyName);
					CConformanceTestCase& testCase = testCaseFor(caseById, individualName, filePath, suiteId);

					if (localPropertyName == QString("usesOntology")) {
						testCase.mOntologyFile = resolveCaseFilePath(caseDir, value);
					} else if (localPropertyName == QString("usesDataset")) {
						// Ontology a SPARQL test loads before the query is answered.
						testCase.mDatasetFile = resolveCaseFilePath(caseDir, value);
					} else if (localPropertyName == QString("expectedFile")) {
						testCase.mExpectedFile = resolveCaseFilePath(caseDir, value);
					} else if (localPropertyName == QString("expectedResult")) {
						// One expected answer; a request with several responses lists them as
						// kt:expectedResponse individuals instead (a value set has no order).
						testCase.mExpectedResultTexts.append(value);
					} else if (localPropertyName == QString("testClass")) {
						testCase.mTestClass = value;
					} else if (localPropertyName == QString("testIndividual")) {
						// Optional restriction for a realization test: only this
						// individual is realized ('realization -x').
						testCase.mTestIndividual = value;
					} else if (localPropertyName == QString("description")) {
						// What the test checks, as a data literal (not as a comment).
						testCase.mDescription = value;
					} else if (localPropertyName == QString("timeoutSeconds")) {
						LOG(WARN, getLogDomain(), logTr("kt:timeoutSeconds on test '%1' in '%2' is ignored; declare a kt:RunConfig and assign it with kt:usesTestRunConfig.").arg(individualName).arg(filePath), this);
					} else if (localPropertyName == QString("task")) {
						LOG(WARN, getLogDomain(), logTr("kt:task on test '%1' in '%2' is no longer read; type the test with its test class (e.g. kt:ConsistencyTest, kt:OWLlinkTest).").arg(individualName).arg(filePath), this);
					} else if (localPropertyName == QString("flaky")) {
						LOG(WARN, getLogDomain(), logTr("kt:flaky on test '%1' in '%2' is no longer read; type the test with kt:FlakyTest.").arg(individualName).arg(filePath), this);
					}
				}
			}


			void CConformanceRunner::parseObjectPropertyAssertions(const QDomElement& root, const QString& filePath, const QString& suiteId, QHash<QString, CConformanceTestCase>& caseById) {
				// ObjectPropertyAssertion(kt:<name>, individual, <target individual>)
				QDomNodeList objectAssertions = root.elementsByTagName("ObjectPropertyAssertion");
				for (int i = 0; i < objectAssertions.count(); ++i) {
					QDomElement assertion = objectAssertions.at(i).toElement();
					QString propertyName = elementIRI(assertion.firstChildElement("ObjectProperty"));
					QString individualName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					if (propertyName.isEmpty() || individualName.isEmpty()) {
						continue;
					}

					QDomElement target = assertion.firstChildElement("NamedIndividual").nextSiblingElement("NamedIndividual");
					if (propertyName.endsWith("knownFailure")) {
						if (caseById.contains(individualName)) {
							CConformanceTestCase& testCase = caseById[individualName];
							testCase.mKnownFailure = true;
							if (!target.isNull()) {
								appendUnique(testCase.mKnownIssueIds, elementIRI(target));
							}
						}
					} else if (propertyName.endsWith("memberOfSuite") && !target.isNull()) {
						// Suites are first-class individuals with their own description and
						// configuration links; a test points at its suite with an object
						// property instead of being bound to the folder implicitly.
						CConformanceTestCase& testCase = testCaseFor(caseById, individualName, filePath, suiteId);
						testCase.mSuiteId = elementIRI(target);
					} else if (propertyName.endsWith("hasStatisticBound") && !target.isNull()) {
						CConformanceTestCase& testCase = testCaseFor(caseById, individualName, filePath, suiteId);
						appendUnique(testCase.mStatisticBoundIds, elementIRI(target));
					} else if (propertyName.endsWith("usesTestRunConfig") && !target.isNull()) {
						// Execution configuration for a test or for a whole suite.
						appendUnique(mRunConfigAssignments[individualName], elementIRI(target));
					} else if (propertyName.endsWith("usesTestSystemConfig") && !target.isNull()) {
						// Reasoner configuration ('-c') for a test or for a whole suite: a
						// kt:SystemConfig individual of an imported ontology (normally
						// Tests/configs/system-configs.owl.xml) that names the file.
						QString configId = elementIRI(target);
						QString configPath = mSystemConfigFiles.value(CConformanceTask::localName(configId));
						if (configPath.isEmpty()) {
							LOG(WARN, getLogDomain(), logTr("System configuration '%1' of '%2' in '%3' is not declared in an imported ontology (kt:SystemConfig with kt:configFile).").arg(configId).arg(individualName).arg(filePath), this);
							mInvalidSubjects.insert(individualName, QString("its system configuration '%1' is not declared").arg(configId));
						} else {
							appendUnique(mSystemConfigAssignments[individualName], configPath);
							mSystemConfigIdByPath.insert(configPath, configId);
						}
					} else if (propertyName.endsWith("onChannel") && !target.isNull()) {
						// Transport the test runs on: kt:CommandLine, kt:OWLlink,
						// kt:OWLlinkServer, kt:SPARQL or kt:SPARQLServer.
						CConformanceChannel::TYPE channel;
						if (CConformanceChannel::typeFromOntologyName(elementIRI(target), channel)) {
							CConformanceTestCase& testCase = testCaseFor(caseById, individualName, filePath, suiteId);
							testCase.mChannel = channel;
							testCase.mHasChannel = true;
						} else {
							LOG(WARN, getLogDomain(), logTr("Unknown channel '%1' for test '%2' in '%3'.").arg(elementIRI(target)).arg(individualName).arg(filePath), this);
						}
					}
				}
			}


			void CConformanceRunner::mapOntologyDocuments(const QStringList& controlFiles) {
				// The shared ontologies live next to the known issues: in the input directory
				// or one of its ancestors (Tests/ for Tests/cases and Tests/redland-cases).
				QStringList sharedDirectories;
				if (!mKnownIssuesFile.isEmpty()) {
					sharedDirectories.append(QFileInfo(mKnownIssuesFile).absolutePath());
				}
				QDir searchDirectory(QFileInfo(mInputDirectory).absoluteFilePath());
				for (int level = 0; level < 4; ++level) {
					sharedDirectories.append(searchDirectory.absolutePath());
					if (searchDirectory.isRoot() || !searchDirectory.cdUp()) {
						break;
					}
				}
				QStringList candidateFiles;
				for (const QString& directoryPath : sharedDirectories) {
					QDir directory(directoryPath);
					candidateFiles << directory.absoluteFilePath("kt-vocabulary.owl.xml") << directory.absoluteFilePath("known-issues.owl.xml")
							<< directory.absoluteFilePath("reasoner-descriptions.owl.xml") << directory.absoluteFilePath("configs/system-configs.owl.xml");
				}
				candidateFiles << controlFiles;
				for (const QString& candidateFile : candidateFiles) {
					if (!QFile::exists(candidateFile)) {
						continue;
					}
					QString ontologyIRI = readOntologyIRI(candidateFile);
					if (!ontologyIRI.isEmpty() && !mOntologyDocuments.contains(ontologyIRI)) {
						mOntologyDocuments.insert(ontologyIRI, QFileInfo(candidateFile).absoluteFilePath());
					}
				}
			}


			QString CConformanceRunner::readOntologyIRI(const QString& filePath) {
				QFile file(filePath);
				if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
					return QString();
				}
				QXmlStreamReader reader(&file);
				while (!reader.atEnd()) {
					if (reader.readNext() == QXmlStreamReader::StartElement) {
						return reader.attributes().value("ontologyIRI").toString();
					}
				}
				return QString();
			}


			void CConformanceRunner::loadImportedOntologies(const QDomElement& root, const QString& filePath) {
				QDomNodeList imports = root.elementsByTagName("Import");
				for (int i = 0; i < imports.count(); ++i) {
					QString importIRI = imports.at(i).toElement().text().trimmed();
					QString importFile = mOntologyDocuments.value(importIRI);
					if (importFile.isEmpty()) {
						QUrl importUrl(importIRI);
						if (importUrl.isLocalFile()) {
							importFile = importUrl.toLocalFile();
						}
					}
					if (importFile.isEmpty() || !QFile::exists(importFile)) {
						LOG(WARN, getLogDomain(), logTr("Import '%1' of '%2' is not a known control ontology; its declarations are not read.").arg(importIRI).arg(filePath), this);
						continue;
					}
					if (mLoadedImportDocuments.contains(importFile)) {
						continue;
					}
					mLoadedImportDocuments.insert(importFile);

					QFile file(importFile);
					QDomDocument document;
					if (!file.open(QIODevice::ReadOnly | QIODevice::Text) || !document.setContent(&file)) {
						LOG(WARN, getLogDomain(), logTr("Cannot read the imported ontology '%1'.").arg(importFile), this);
						continue;
					}
					QDomElement importedRoot = document.documentElement();
					parseSystemConfigDeclarations(importedRoot, importFile);
					loadImportedOntologies(importedRoot, importFile);
				}
			}


			void CConformanceRunner::parseSystemConfigDeclarations(const QDomElement& root, const QString& filePath) {
				// ClassAssertion(kt:SystemConfig, kt:config-...) and kt:configFile, relative to
				// the declaring ontology.
				QSet<QString> configIds;
				QDomNodeList classAssertions = root.elementsByTagName("ClassAssertion");
				for (int i = 0; i < classAssertions.count(); ++i) {
					QDomElement assertion = classAssertions.at(i).toElement();
					if (CConformanceTask::localName(elementIRI(assertion.firstChildElement("Class"))) == QString("SystemConfig")) {
						configIds.insert(CConformanceTask::localName(elementIRI(assertion.firstChildElement("NamedIndividual"))));
					}
				}
				QDir declaringDirectory = QFileInfo(filePath).absoluteDir();
				QDomNodeList dataAssertions = root.elementsByTagName("DataPropertyAssertion");
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					QString configId = CConformanceTask::localName(elementIRI(assertion.firstChildElement("NamedIndividual")));
					QDomElement literal = assertion.firstChildElement("Literal");
					if (configIds.contains(configId) && !literal.isNull()
							&& CConformanceTask::localName(elementIRI(assertion.firstChildElement("DataProperty"))) == QString("configFile")) {
						mSystemConfigFiles.insert(configId, resolveCaseFilePath(declaringDirectory, literal.text().trimmed()));
					}
				}
			}


			QString CConformanceRunner::resolveCaseFilePath(const QDir& caseDir, const QString& path) {
				if (path.isEmpty() || QDir::isAbsolutePath(path)) {
					return path;
				}
				return QDir::cleanPath(caseDir.absoluteFilePath(path));
			}


			void CConformanceRunner::loadKnownIssues() {
				// The known-issue ontology is shared by all suites and is therefore
				// searched next to the input directory and in its ancestors. An
				// explicit Konclude.Conformance.KnownIssuesFile wins.
				QString knownIssuesFile = mKnownIssuesFile;
				if (knownIssuesFile.isEmpty()) {
					QDir searchDirectory(QFileInfo(mInputDirectory).absoluteFilePath());
					for (int level = 0; level < 4 && !searchDirectory.isRoot(); ++level) {
						QString candidate = searchDirectory.absoluteFilePath("known-issues.owl.xml");
						if (QFile::exists(candidate)) {
							knownIssuesFile = candidate;
							break;
						}
						if (!searchDirectory.cdUp()) {
							break;
						}
					}
				}
				if (knownIssuesFile.isEmpty() || !QFile::exists(knownIssuesFile)) {
					return;
				}

				QFile file(knownIssuesFile);
				if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
					LOG(WARN, getLogDomain(), logTr("Cannot open known-issue ontology '%1'.").arg(knownIssuesFile), this);
					return;
				}
				QDomDocument document;
				QString errorMessage;
				int errorLine = 0;
				int errorColumn = 0;
				bool parsed = document.setContent(&file, &errorMessage, &errorLine, &errorColumn);
				file.close();
				if (!parsed) {
					LOG(WARN, getLogDomain(), logTr("Cannot parse known-issue ontology '%1' (%2 at line %3).").arg(knownIssuesFile).arg(errorMessage).arg(errorLine), this);
					return;
				}

				QDomElement root = document.documentElement();
				QHash<QString, CConformanceKnownIssue> issues;
				QSet<QString> issueTypes;
				issueTypes << "ReasonerBug" << "UnsupportedFeature" << "PerformanceIssue" << "CorpusLimitation";

				QDomNodeList classAssertions = root.elementsByTagName("ClassAssertion");
				for (int i = 0; i < classAssertions.count(); ++i) {
					QDomElement assertion = classAssertions.at(i).toElement();
					QString className = CConformanceTask::localName(elementIRI(assertion.firstChildElement("Class")));
					QString issueName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					if (issueName.isEmpty()) {
						continue;
					}
					CConformanceKnownIssue issue = issues.value(issueName);
					issue.mId = issueName;
					if (issueTypes.contains(className)) {
						issue.mType = className;
					} else {
						// kt:OpenIssue / kt:FixedIssue: whether the issue still affects its tests.
						CConformanceKnownIssue::stateFromClassName(className, issue.mState);
					}
					issues.insert(issueName, issue);
				}

				QDomNodeList dataAssertions = root.elementsByTagName("DataPropertyAssertion");
				for (int i = 0; i < dataAssertions.count(); ++i) {
					QDomElement assertion = dataAssertions.at(i).toElement();
					QString propertyName = CConformanceTask::localName(elementIRI(assertion.firstChildElement("DataProperty")));
					QString issueName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					QDomElement literal = assertion.firstChildElement("Literal");
					if (issueName.isEmpty() || literal.isNull()) {
						continue;
					}
					CConformanceKnownIssue issue = issues.value(issueName);
					issue.mId = issueName;
					QString value = literal.text().trimmed();
					if (QString::compare(propertyName, "status", Qt::CaseInsensitive) == 0) {
						LOG(WARN, getLogDomain(), logTr("kt:status of issue '%1' in '%2' is no longer read; type the issue with kt:OpenIssue or kt:FixedIssue.").arg(issueName).arg(knownIssuesFile), this);
					} else if (QString::compare(propertyName, "description", Qt::CaseInsensitive) == 0) {
						issue.mDescription = value;
					} else if (QString::compare(propertyName, "tracker", Qt::CaseInsensitive) == 0) {
						issue.mTracker = value;
					}
					issues.insert(issueName, issue);
				}

				QHash<QString, QStringList> issuesByTest;
				QSet<QString> affectedIssues;
				QDomNodeList objectAssertions = root.elementsByTagName("ObjectPropertyAssertion");
				for (int i = 0; i < objectAssertions.count(); ++i) {
					QDomElement assertion = objectAssertions.at(i).toElement();
					QString propertyName = CConformanceTask::localName(elementIRI(assertion.firstChildElement("ObjectProperty")));
					if (QString::compare(propertyName, "affectsTest", Qt::CaseInsensitive) != 0) {
						continue;
					}
					QString issueName = elementIRI(assertion.firstChildElement("NamedIndividual"));
					QDomElement target = assertion.firstChildElement("NamedIndividual").nextSiblingElement("NamedIndividual");
					if (issueName.isEmpty() || target.isNull()) {
						continue;
					}
					if (issues.value(issueName).mState == CConformanceKnownIssue::STATE::FIXED) {
						continue;
					}
					appendUnique(issuesByTest[elementIRI(target)], issueName);
					affectedIssues.insert(issueName);
				}

				mKnownIssues = issues;
				mKnownIssuesByTest = issuesByTest;
				LOG(INFO, getLogDomain(), logTr("Loaded %1 open known issue(s) affecting %2 test(s) from '%3'.")
						.arg(affectedIssues.count()).arg(issuesByTest.count()).arg(knownIssuesFile), this);
			}


			bool CConformanceRunner::finalizeTestCase(CConformanceTestCase& testCase) {
				if (!testCase.mInvalidReason.isEmpty()) {
					LOG(WARN, getLogDomain(), logTr("Test '%1' in '%2' is skipped: %3.").arg(testCase.mId).arg(testCase.mControlFile).arg(testCase.mInvalidReason), this);
					return false;
				}
				if (!testCase.mHasTask || testCase.mOntologyFile.isEmpty()) {
					return false;
				}

				testCase.mExpectedVerdicts.clear();
				// Classification and realization always compare result files; OWLlink
				// and SPARQL do so when the description declares kt:expectedFile.
				// Otherwise those tasks compare the boolean answer(s) declared with
				// kt:expectedResult.
				bool fileComparison = (testCase.mTask == CConformanceTask::TYPE::CLASS_CLASSIFICATION
						|| testCase.mTask == CConformanceTask::TYPE::CLASS_REALIZATION)
						|| ((testCase.mTask == CConformanceTask::TYPE::OWLLINK || testCase.mTask == CConformanceTask::TYPE::SPARQL)
							&& !testCase.mExpectedFile.isEmpty());
				if (fileComparison) {
					if (testCase.mExpectedFile.isEmpty()) {
						return false;
					}
					testCase.mExpectedVerdicts.append(CConformanceTask::VERDICT::POSITIVE);
				} else {
					for (const QString& expectedText : testCase.mExpectedResultTexts) {
						CConformanceTask::VERDICT expectedVerdict;
						if (!CConformanceTask::verdictFromString(testCase.mTask, expectedText, expectedVerdict)) {
							return false;
						}
						testCase.mExpectedVerdicts.append(expectedVerdict);
					}
					if (testCase.mExpectedVerdicts.isEmpty()) {
						return false;
					}
					if (testCase.mTask != CConformanceTask::TYPE::OWLLINK && testCase.mExpectedVerdicts.count() > 1) {
						LOG(WARN, getLogDomain(), logTr("Test '%1' in '%2' declares %3 expected results; task '%4' uses only the first.")
								.arg(testCase.mId).arg(testCase.mControlFile).arg(testCase.mExpectedVerdicts.count())
								.arg(CConformanceTask::typeToString(testCase.mTask)), this);
						testCase.mExpectedVerdicts = testCase.mExpectedVerdicts.mid(0, 1);
					}
				}
				testCase.mExpectedVerdict = testCase.mExpectedVerdicts.first();

				if (testCase.mTask == CConformanceTask::TYPE::SATISFIABILITY && testCase.mTestClass.isEmpty()) {
					return false;
				}

				if (!testCase.mHasChannel) {
					testCase.mChannel = CConformanceChannel::typeDefaultForTask(testCase.mTask);
				}
				if (!CConformanceChannel::typeIsSupportedForTask(testCase.mChannel, testCase.mTask)) {
					LOG(WARN, getLogDomain(), logTr("Channel '%1' cannot execute task '%2' (test '%3' in '%4').")
							.arg(CConformanceChannel::typeToString(testCase.mChannel))
							.arg(CConformanceTask::typeToString(testCase.mTask))
							.arg(testCase.mId).arg(testCase.mControlFile), this);
					return false;
				}
				if (testCase.mChannel == CConformanceChannel::TYPE::SPARQL_SERVER && testCase.mDatasetFile.isEmpty()) {
					LOG(WARN, getLogDomain(), logTr("SPARQL server test '%1' in '%2' requires kt:usesDataset.").arg(testCase.mId).arg(testCase.mControlFile), this);
					return false;
				}
				testCase.mInterface = CConformanceChannel::typeToString(testCase.mChannel);
				return true;
			}


			CConformanceTestSuite CConformanceRunner::suiteFor(const QString& suiteId) const {
				if (mSuites.contains(suiteId)) {
					return mSuites.value(suiteId);
				}
				CConformanceTestSuite suite;
				suite.mId = suiteId;
				suite.mName = CConformanceTask::localName(suiteId);
				return suite;
			}


			CConformanceRunConfig CConformanceRunner::resolveRunConfig(const QString& runConfigId) {
				CConformanceRunConfig runConfig;
				if (mRunConfigs.contains(runConfigId)) {
					runConfig = mRunConfigs.value(runConfigId);
				} else if (runConfigId != QString("default")) {
					LOG(WARN, getLogDomain(), logTr("Unknown run configuration '%1'; using the built-in default.").arg(runConfigId), this);
				}

				if (runConfig.mId.isEmpty()) {
					runConfig.mId = QString("default");
					runConfig.mName = QString("default");
				}
				if (runConfig.mTimeoutSeconds <= 0) {
					runConfig.mTimeoutSeconds = mTimeoutSeconds;
				}
				if (runConfig.mRepeatCount <= 0) {
					runConfig.mRepeatCount = mRepeatCount;
				}
				return runConfig;
			}


			QStringList CConformanceRunner::effectiveRunConfigIds(const CConformanceTestCase& testCase) const {
				// Test-level assignments first, then the suite's, without duplicates.
				QStringList runConfigIds;
				for (const QString& runConfigId : mRunConfigAssignments.value(testCase.mId)) {
					appendUnique(runConfigIds, runConfigId);
				}
				for (const QString& runConfigId : mRunConfigAssignments.value(testCase.mSuiteId)) {
					appendUnique(runConfigIds, runConfigId);
				}
				if (runConfigIds.isEmpty()) {
					runConfigIds.append(QString("default"));
				}
				return runConfigIds;
			}


			QStringList CConformanceRunner::effectiveSystemConfigPaths(const CConformanceTestCase& testCase) const {
				// Test-level assignments first, then the suite's, without duplicates.
				QStringList systemConfigPaths;
				for (const QString& configPath : mSystemConfigAssignments.value(testCase.mId)) {
					appendUnique(systemConfigPaths, configPath);
				}
				for (const QString& configPath : mSystemConfigAssignments.value(testCase.mSuiteId)) {
					appendUnique(systemConfigPaths, configPath);
				}
				if (systemConfigPaths.isEmpty()) {
					// Suite-wide default of the runner, or "no -c" when none is configured.
					systemConfigPaths.append(mConfigFile);
				}
				return systemConfigPaths;
			}


			void CConformanceRunner::buildExecutionPlan() {
				mExecutions.clear();
				for (const CConformanceTestCase& testCase : mTestCases) {
					CConformanceTestSuite suite = suiteFor(testCase.mSuiteId);
					QStringList runConfigIds = effectiveRunConfigIds(testCase);
					QStringList systemConfigPaths = effectiveSystemConfigPaths(testCase);

					for (const QString& runConfigId : runConfigIds) {
						CConformanceRunConfig runConfig = resolveRunConfig(runConfigId);
						for (const QString& systemConfigPath : systemConfigPaths) {
							CConformanceExecution execution;
							execution.mTestCase = testCase;
							execution.mRunConfig = runConfig;
							execution.mSystemConfigPath = systemConfigPath;
							execution.mSuiteId = suite.mId;
							execution.mSuiteName = suite.getDisplayName();
							mExecutions.append(execution);
						}
					}
				}
			}

			QString CConformanceRunner::sanitizeFileName(const QString& name) const {
				QString cleanedName = name;
				for (int i = 0; i < cleanedName.size(); ++i) {
					const QChar c = cleanedName.at(i);
					if (!c.isLetterOrNumber() && c != '.' && c != '_' && c != '-') {
						cleanedName[i] = QChar('_');
					}
				}
				return cleanedName;
			}


			QString CConformanceRunner::resolveOutputDirectory() {
				// The per-test output files are companions of the result ontology and
				// live in a 'test-outputs' folder next to it. Without a result ontology
				// they go to a temporary directory instead of polluting the input tree.
				QString directoryPath;
				if (!mOutputFile.isEmpty()) {
					directoryPath = QDir::cleanPath(QFileInfo(mOutputFile).absolutePath() + "/test-outputs");
				} else {
					directoryPath = QDir::cleanPath(QDir::tempPath() + "/konclude-conformance");
				}

				QDir directory(directoryPath);
				if (!directory.exists() && !directory.mkpath(directoryPath)) {
					LOG(ERROR, getLogDomain(), logTr("Cannot create output directory '%1'.").arg(directoryPath), this);
					return QString();
				}
				return directoryPath;
			}


			QString CConformanceRunner::resolveExecutionFileBase(const CConformanceExecution& execution, qint64 runIndex) const {
				// The configuration combination is part of the name, so different
				// configurations of the same test do not overwrite each other's logs.
				QString fileName = sanitizeFileName(execution.mTestCase.mId);
				fileName += QString("-%1").arg(sanitizeFileName(execution.mRunConfig.getDisplayName()));
				fileName += QString("-%1").arg(sanitizeFileName(execution.getSystemConfigName()));
				if (execution.mRunConfig.mRepeatCount > 1) {
					fileName += QString("-r%1").arg(runIndex);
				}
				return fileName;
			}


			QString CConformanceRunner::resolveOutputLogFilePath(const CConformanceExecution& execution, qint64 runIndex) {
				if (mOutputFile.isEmpty()) {
					return QString();
				}
				QString directoryPath = resolveOutputDirectory();
				if (directoryPath.isEmpty()) {
					return QString();
				}
				return QDir(directoryPath).absoluteFilePath(resolveExecutionFileBase(execution, runIndex) + ".log");
			}


			QString CConformanceRunner::resolveResponseFilePath(const CConformanceExecution& execution, qint64 runIndex) {
				QString directoryPath = resolveOutputDirectory();
				if (directoryPath.isEmpty()) {
					return QString();
				}

				QString fileName = resolveExecutionFileBase(execution, runIndex);
				switch (execution.mTestCase.mTask) {
					case CConformanceTask::TYPE::CLASS_CLASSIFICATION:
						fileName += "-classification.owl.xml";
						break;
					case CConformanceTask::TYPE::OWLLINK:
						fileName += "-response.xml";
						break;
					default:
						fileName += "-response.txt";
						break;
				}
				return QDir(directoryPath).absoluteFilePath(fileName);
			}

			CConformanceTestResult CConformanceRunner::executeTestRun(const CConformanceExecution& execution, int workerIndex, const QString& threadId) {
				CConformanceTestResult result;
				result.mWorkerIndex = workerIndex;
				result.mThreadId = threadId;
				result.mId = execution.mTestCase.mId;
				result.mControlOntologyIRI = execution.mTestCase.mControlOntologyIRI;
				result.mTask = execution.mTestCase.mTask;
				result.mInterface = execution.mTestCase.mInterface;
				result.mExpectedVerdict = execution.mTestCase.mExpectedVerdict;
				result.mSuiteId = execution.mSuiteId;
				result.mSuiteName = execution.mSuiteName;
				result.mDescription = execution.mTestCase.mDescription;
				result.mSuiteDescription = mSuites.value(execution.mSuiteId).mDescription;
				result.mRunConfigId = execution.mRunConfig.mId;
				result.mRunConfigName = execution.mRunConfig.getDisplayName();
				result.mSystemConfigPath = execution.mSystemConfigPath;
				result.mSystemConfigId = mSystemConfigIdByPath.value(execution.mSystemConfigPath);
				result.mSystemConfigName = execution.getSystemConfigName();
				for (const QString& issueId : execution.mTestCase.mKnownIssueIds) {
					CConformanceKnownIssue issue = mKnownIssues.value(issueId);
					result.mKnownIssueIds.append(issueId);
					result.mKnownIssueTypes.append(issue.mType.isEmpty() ? QString("unknown") : issue.mType);
					result.mKnownIssueDescriptions.append(issue.mDescription);
				}

				qint64 timeoutMs = execution.mRunConfig.mTimeoutSeconds * 1000;

				QScopedPointer<CConformanceTaskHandler> handler(
						CConformanceTaskHandlerFactory::createHandler(execution.mTestCase.mTask, execution.mTestCase.mChannel, execution.mTestCase, resolveBinaryFile(), execution.mSystemConfigPath));
				if (handler.isNull()) {
					result.mOutcome = CConformanceOutcome::TYPE::FAIL;
					result.mExplanation = QString("no handler for task '%1'").arg(CConformanceTask::typeToString(execution.mTestCase.mTask));
					return result;
				}

				QElapsedTimer timer;
				timer.start();

				CConformanceTaskResult lastTaskResult;
				bool isFirstRun = true;
				bool sameObservation = true;
				bool sawTimeout = false;
				for (qint64 runIndex = 0; runIndex < execution.mRunConfig.mRepeatCount; ++runIndex) {
					QString logFilePath = resolveOutputLogFilePath(execution, runIndex);
					QString responseFilePath = resolveResponseFilePath(execution, runIndex);

					CConformanceTaskResult taskResult = handler->run(timeoutMs, logFilePath, responseFilePath);

					if (!logFilePath.isEmpty()) {
						result.mOutputLogFile = logFilePath;
					}
					if (!responseFilePath.isEmpty()) {
						result.mResponseFile = responseFilePath;
					}
					if (taskResult.mStatus == CConformanceTaskResult::STATUS::TIMEOUT) {
						sawTimeout = true;
					}
					if (!isFirstRun && !taskResult.isSameObservationAs(lastTaskResult)) {
						sameObservation = false;
					}
					lastTaskResult = taskResult;
					isFirstRun = false;
				}

				result.mActualVerdict = lastTaskResult.mVerdict;
				result.mExplanation = lastTaskResult.mExplanation;

				CConformanceOutcome::TYPE observedOutcome = CConformanceOutcome::TYPE::FAIL;
				if (!sameObservation) {
					observedOutcome = CConformanceOutcome::TYPE::FLAKY;
				} else if (sawTimeout) {
					observedOutcome = CConformanceOutcome::TYPE::TIMEOUT;
				} else if (lastTaskResult.mStatus != CConformanceTaskResult::STATUS::EXECUTION_ERROR && lastTaskResult.isMatched()) {
					observedOutcome = CConformanceOutcome::TYPE::PASS;
				}
				// a right answer passes only when the processing statistics are within the bounds of the test as well
				if (observedOutcome == CConformanceOutcome::TYPE::PASS && !execution.mTestCase.mStatisticBoundIds.isEmpty()) {
					QString statisticsExplanation;
					if (!checkStatisticBounds(execution, timeoutMs, result.mObservedStatistics, statisticsExplanation)) {
						observedOutcome = CConformanceOutcome::TYPE::FAIL;
						result.mExplanation = statisticsExplanation;
					}
				}
				result.mDurationMs = timer.elapsed();
				result.mOutcome = getReportedOutcome(execution.mTestCase, observedOutcome);
				return result;
			}


			bool CConformanceRunner::checkStatisticBounds(const CConformanceExecution& execution, qint64 timeoutMs, QStringList& observedStatistics, QString& explanation) {
				const CConformanceTestCase& testCase = execution.mTestCase;
				QList<CConformanceStatisticBound> bounds;
				for (const QString& boundId : testCase.mStatisticBoundIds) {
					if (!mStatisticBounds.contains(boundId) || mStatisticBounds.value(boundId).mStatisticName.isEmpty()) {
						explanation = QString("statistic bound '%1' is not declared (kt:statisticName)").arg(boundId);
						return false;
					}
					bounds.append(mStatisticBounds.value(boundId));
				}

				QString directoryPath = resolveOutputDirectory();
				QScopedPointer<QTemporaryDir> temporaryDirectory;
				if (directoryPath.isEmpty()) {
					temporaryDirectory.reset(new QTemporaryDir());
					directoryPath = temporaryDirectory->path();
				}
				QString fileBase = resolveExecutionFileBase(execution, 0);
				QString requestFilePath;
				QString configFilePath;
				if (!CConformanceStatisticsTaskHandler::prepareStatisticsFiles(testCase, execution.mSystemConfigPath, directoryPath, fileBase, requestFilePath, configFilePath, explanation)) {
					return false;
				}
				// the statistics are always read from a file response, also for tests that run on a server channel
				CConformanceTestCase statisticsTestCase = testCase;
				statisticsTestCase.mChannel = CConformanceChannel::TYPE::COMMAND_LINE;
				CConformanceStatisticsTaskHandler handler(statisticsTestCase, resolveBinaryFile(), configFilePath, requestFilePath);
				QDir directory(directoryPath);
				CConformanceTaskResult statisticsResult = handler.run(timeoutMs, directory.absoluteFilePath(fileBase + "-statistics-output.log"), directory.absoluteFilePath(fileBase + "-statistics-response.xml"));
				if (statisticsResult.mStatus == CConformanceTaskResult::STATUS::TIMEOUT) {
					explanation = QString("the statistics run timed out");
					return false;
				}
				if (statisticsResult.mStatus != CConformanceTaskResult::STATUS::COMPLETED) {
					explanation = statisticsResult.mExplanation.isEmpty() ? QString("the statistics run failed") : statisticsResult.mExplanation;
					return false;
				}

				bool allSatisfied = true;
				for (const CConformanceStatisticBound& bound : bounds) {
					if (!statisticsResult.mStatistics.contains(bound.mStatisticName)) {
						observedStatistics.append(QString("%1 not reported (%2)").arg(bound.mStatisticName).arg(bound.describe()));
						if (allSatisfied) {
							explanation = QString("statistic '%1' is not reported by the statistics run").arg(bound.mStatisticName);
						}
						allSatisfied = false;
						continue;
					}
					qint64 value = statisticsResult.mStatistics.value(bound.mStatisticName);
					observedStatistics.append(QString("%1 = %2 (%3)").arg(bound.mStatisticName).arg(value).arg(bound.describe()));
					if (!bound.isSatisfiedBy(value)) {
						if (allSatisfied) {
							explanation = QString("statistic %1 = %2 violates %3").arg(bound.mStatisticName).arg(value).arg(bound.describe());
						}
						allSatisfied = false;
					}
				}
				return allSatisfied;
			}


			void CConformanceRunner::parseStatisticBoundAssertion(const QString& boundId, const QString& propertyName, const QString& value, const QString& filePath) {
				CConformanceStatisticBound& bound = mStatisticBounds[boundId];
				bound.mId = boundId;
				bool valueOk = true;
				if (propertyName.endsWith("statisticName")) {
					bound.mStatisticName = value;
				} else if (propertyName.endsWith("statisticMaximum")) {
					bound.mMaximum = value.toLongLong(&valueOk);
					bound.mHasMaximum = valueOk;
				} else if (propertyName.endsWith("statisticMinimum")) {
					bound.mMinimum = value.toLongLong(&valueOk);
					bound.mHasMinimum = valueOk;
				} else if (propertyName.endsWith("description")) {
					bound.mDescription = value;
				}
				if (!valueOk) {
					LOG(WARN, getLogDomain(), logTr("Statistic bound '%1' in '%2' has the non-integer value '%3'; the bound is ignored.").arg(boundId).arg(filePath).arg(value), this);
				}
			}


			CConformanceOutcome::TYPE CConformanceRunner::getReportedOutcome(const CConformanceTestCase& testCase, CConformanceOutcome::TYPE observedOutcome) {
				if (observedOutcome == CConformanceOutcome::TYPE::PASS) {
					// a flaky test is expected to pass at times, its pass does not mean that a known issue is fixed
					if (testCase.mKnownFailure && !testCase.mFlaky) {
						return CConformanceOutcome::TYPE::FIXED;
					}
					return CConformanceOutcome::TYPE::PASS;
				}
				if (testCase.mKnownFailure || testCase.mFlaky) {
					return CConformanceOutcome::TYPE::KNOWN;
				}
				return observedOutcome;
			}


			void CConformanceRunner::writeResults(const QList<CConformanceTestResult>& results) {
				if (mOutputFile.isEmpty()) {
					return;
				}

				QScopedPointer<CConformanceResultWriter> writer(CConformanceResultWriterFactory::createWriter(mOutputFile));
				if (writer.isNull()) {
					LOG(ERROR, getLogDomain(), logTr("Unsupported result ontology format for '%1'.").arg(mOutputFile), this);
					return;
				}
				CConformanceRunInfo runInfo;
				runInfo.mStartTime = mRunStartTime;
				runInfo.mReasonerVersion = CKoncludeInfo::getKoncludeVersionString();
				runInfo.mInputDirectory = QFileInfo(mInputDirectory).absoluteFilePath();
				writer->writeResults(mOutputFile, runInfo, results);
			}

			void CConformanceRunner::reportProgress(int completedCount, qint64 runStartMSecs, qint64& lastProgressMSecs) {
				if (mProgressIntervalSeconds <= 0) {
					return;
				}
				qint64 nowMSecs = QDateTime::currentMSecsSinceEpoch();
				if (nowMSecs - lastProgressMSecs < mProgressIntervalSeconds * 1000) {
					return;
				}
				lastProgressMSecs = nowMSecs;

				qint64 elapsedMSecs = nowMSecs - runStartMSecs;
				qint64 averageMSecsPerTest = completedCount > 0 ? elapsedMSecs / completedCount : 0;
				qint64 remainingMSecs = averageMSecsPerTest * (mExecutions.count() - completedCount);
				LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatProgressLine(completedCount, mExecutions.count(), elapsedMSecs, remainingMSecs)), this);
			}


			void CConformanceRunner::logOutcomeLines(const QMap<CConformanceOutcome::TYPE, int>& outcomeCounts, bool includeZeroOutcomes) {
				for (const QString& outcomeLine : CConformanceReporter::formatOutcomeLines(outcomeCounts, includeZeroOutcomes)) {
					LOG(INFO, getLogDomain(), logTr("%1").arg(QString("  ") + outcomeLine), this);
				}
			}


			void CConformanceRunner::logNonPassingOutcomeLines(const QMap<CConformanceOutcome::TYPE, int>& outcomeCounts) {
				for (CConformanceOutcome::TYPE outcome : CConformanceOutcome::allTypes()) {
					if (outcome == CConformanceOutcome::TYPE::PASS) {
						continue;
					}
					int count = outcomeCounts.value(outcome, 0);
					if (count > 0) {
						LOG(INFO, getLogDomain(), logTr("%1").arg(QString("  %1 %2")
								.arg(count).arg(CConformanceOutcome::typeToDescription(outcome))), this);
					}
				}
			}


			void CConformanceRunner::logKnownIssueSummary(const QList<CConformanceTestResult>& results) {
				QMap<QString, QMap<QString, int> > issueCountsByType;
				for (const CConformanceTestResult& result : results) {
					if (result.mOutcome != CConformanceOutcome::TYPE::KNOWN) {
						continue;
					}
					for (int i = 0; i < result.mKnownIssueIds.count(); ++i) {
						QString type = result.mKnownIssueTypes.value(i, QString("unknown"));
						issueCountsByType[type][result.mKnownIssueIds.at(i)]++;
					}
				}
				if (issueCountsByType.isEmpty()) {
					return;
				}

				LOG(INFO, getLogDomain(), logTr("Known issues by type:"), this);
				for (const QString& type : issueCountsByType.keys()) {
					QMap<QString, int> issueCounts = issueCountsByType.value(type);
					int typeCount = 0;
					for (const int& count : issueCounts) {
						typeCount += count;
					}
					LOG(INFO, getLogDomain(), logTr("  %1: %2 test execution(s), %3 issue(s)")
							.arg(type).arg(typeCount).arg(issueCounts.count()), this);
					for (const QString& issueId : issueCounts.keys()) {
						CConformanceKnownIssue issue = mKnownIssues.value(issueId);
						QString description = issue.mDescription.isEmpty() ? QString("(no description)") : issue.mDescription;
						LOG(INFO, getLogDomain(), logTr("    %1 (%2): %3")
								.arg(issueId).arg(issueCounts.value(issueId)).arg(description), this);
					}
				}
			}

			int CConformanceRunner::run() {

				LOG(INFO, getLogDomain(), logTr("Starting conformance run in '%1'.").arg(mInputDirectory), this);
				mRunStartTime = QDateTime::currentDateTimeUtc();

				loadKnownIssues();
				QStringList controlFiles = discoverControlOntologies();
				mapOntologyDocuments(controlFiles);
				LOG(INFO, getLogDomain(), logTr("Discovered %1 control ontologies (*.kt.owl.xml).").arg(controlFiles.count()), this);
				for (const QString& controlFile : controlFiles) {
					parseControlOntology(controlFile);
				}

				buildExecutionPlan();
				LOG(INFO, getLogDomain(), logTr("Collected %1 test case(s) in %2 suite(s), scheduled %3 test execution(s).")
						.arg(mTestCases.count()).arg(mSuites.count()).arg(mExecutions.count()), this);
				// Executions currently run one after another, so exactly one worker is
				// active even when more jobs were requested.
				const int effectiveWorkerCount = 1;
				LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatWorkersLine(effectiveWorkerCount, mExecutions.count())), this);

				// Which suite is executed with which configuration combinations.
				QMap<QString, QString> suiteNames;
				QMap<QString, QStringList> suiteRunConfigNames;
				QMap<QString, QStringList> suiteSystemConfigNames;
				for (const CConformanceExecution& execution : mExecutions) {
					suiteNames[execution.mSuiteId] = execution.mSuiteName;
					appendUnique(suiteRunConfigNames[execution.mSuiteId], execution.mRunConfig.getDisplayName());
					appendUnique(suiteSystemConfigNames[execution.mSuiteId], execution.getSystemConfigName());
				}
				for (const QString& suiteId : suiteNames.keys()) {
					LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatSuiteConfigurationLine(
							suiteNames.value(suiteId), suiteRunConfigNames.value(suiteId), suiteSystemConfigNames.value(suiteId))), this);
				}

				QList<CConformanceTestResult> results;
				QList<CConformanceTestResult> failingResults;
				QMap<CConformanceOutcome::TYPE, int> totalOutcomeCounts;
				QMap<CConformanceTask::TYPE, QMap<CConformanceOutcome::TYPE, int> > typeOutcomeCounts;
				QMap<QString, QMap<CConformanceOutcome::TYPE, int> > interfaceOutcomeCounts;
				QMap<QString, QMap<CConformanceOutcome::TYPE, int> > suiteOutcomeCounts;

				qint64 runStartMSecs = QDateTime::currentMSecsSinceEpoch();
				qint64 lastProgressMSecs = runStartMSecs;
				qint64 maxDurationMSecs = 0;

				QString threadId = QString("0x%1").arg((quintptr)QThread::currentThreadId(), 0, 16);
				int executionIndex = 0;
				for (const CConformanceExecution& execution : mExecutions) {
					++executionIndex;
					// Logged before the run so a hanging test is identifiable, including
					// the interface it uses and the worker/thread that runs it.
					LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatStartLine(
							execution, effectiveWorkerCount, threadId, executionIndex, mExecutions.count())), this);

					CConformanceTestResult result = executeTestRun(execution, effectiveWorkerCount, threadId);
					results.append(result);
					totalOutcomeCounts[result.mOutcome]++;
					typeOutcomeCounts[result.mTask][result.mOutcome]++;
					interfaceOutcomeCounts[result.mInterface][result.mOutcome]++;
					suiteOutcomeCounts[result.mSuiteId][result.mOutcome]++;
					if (result.mDurationMs > maxDurationMSecs) {
						maxDurationMSecs = result.mDurationMs;
					}

					reportProgress(results.count(), runStartMSecs, lastProgressMSecs);

					QString line = CConformanceReporter::formatResultLine(result);
					if (result.isFailing()) {
						failingResults.append(result);
						// Failing tests are reported as log errors so they stand out.
						LOG(ERROR, getLogDomain(), logTr("%1").arg(line), this);
					} else {
						LOG(INFO, getLogDomain(), logTr("%1").arg(line), this);
					}
				}

				// Timing directly after the last execution and before the breakdown.
				qint64 totalMSecs = QDateTime::currentMSecsSinceEpoch() - runStartMSecs;
				LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatTotalTimeLine(totalMSecs, mExecutions.count(), maxDurationMSecs)), this);

				// Overall summary: header line, then each outcome count on its own line.
				LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatSummaryHeader(controlFiles.count(), mTestCases.count(), mSuites.count(), mExecutions.count())), this);
				logOutcomeLines(totalOutcomeCounts, true);
				logKnownIssueSummary(results);

				// Per-suite, per-task and per-interface breakdown. Categories without a
				// non-passing execution are omitted; passed executions are not repeated.
				for (const QString& suiteId : suiteOutcomeCounts.keys()) {
					QMap<CConformanceOutcome::TYPE, int> singleSuiteOutcomeCounts = suiteOutcomeCounts.value(suiteId);
					int total = 0;
					for (const int& count : singleSuiteOutcomeCounts) {
						total += count;
					}
					if (total <= singleSuiteOutcomeCounts.value(CConformanceOutcome::TYPE::PASS, 0)) {
						continue;
					}
					LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatCategoryHeader("suite", suiteNames.value(suiteId), singleSuiteOutcomeCounts)), this);
					logNonPassingOutcomeLines(singleSuiteOutcomeCounts);
				}
				for (CConformanceTask::TYPE taskType : typeOutcomeCounts.keys()) {
					QMap<CConformanceOutcome::TYPE, int> taskOutcomeCounts = typeOutcomeCounts.value(taskType);
					int total = 0;
					for (const int& count : taskOutcomeCounts) {
						total += count;
					}
					if (total <= taskOutcomeCounts.value(CConformanceOutcome::TYPE::PASS, 0)) {
						continue;
					}
					LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatCategoryHeader("test type", CConformanceTask::typeToString(taskType), taskOutcomeCounts)), this);
					logNonPassingOutcomeLines(taskOutcomeCounts);
				}
				for (const QString& interfaceName : interfaceOutcomeCounts.keys()) {
					QMap<CConformanceOutcome::TYPE, int> interfaceTaskOutcomeCounts = interfaceOutcomeCounts.value(interfaceName);
					int total = 0;
					for (const int& count : interfaceTaskOutcomeCounts) {
						total += count;
					}
					if (total <= interfaceTaskOutcomeCounts.value(CConformanceOutcome::TYPE::PASS, 0)) {
						continue;
					}
					LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatCategoryHeader("interface", interfaceName, interfaceTaskOutcomeCounts)), this);
					logNonPassingOutcomeLines(interfaceTaskOutcomeCounts);
				}

				// Clear completion message (also covers the case with no failures).
				LOG(INFO, getLogDomain(), logTr("%1").arg(CConformanceReporter::formatFinishedLine(failingResults.count(), mExecutions.count())), this);

				// List all failing tests again at the end, as errors.
				if (!failingResults.isEmpty()) {
					LOG(ERROR, getLogDomain(), logTr("The following tests failed:"), this);
					for (const CConformanceTestResult& failedResult : failingResults) {
						LOG(ERROR, getLogDomain(), logTr("%1").arg(QString("  ") + CConformanceReporter::formatResultLine(failedResult)), this);
					}
				}

				writeResults(results);

				int failureCount = 0;
				for (CConformanceOutcome::TYPE outcome : CConformanceOutcome::allTypes()) {
					if (CConformanceOutcome::typeIsFailing(outcome)) {
						failureCount += totalOutcomeCounts.value(outcome, 0);
					}
				}
				return failureCount;
			}

		}; // end namespace Conformance

	}; // end namespace Test

}; // end namespace Konclude
