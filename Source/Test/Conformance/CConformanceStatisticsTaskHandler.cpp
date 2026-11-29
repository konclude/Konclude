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

#include "CConformanceStatisticsTaskHandler.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QUrl>
#include <QDomDocument>
#include <QDomElement>
#include <QDomNodeList>


namespace Konclude {

	namespace Test {

		namespace Conformance {


			CConformanceStatisticsTaskHandler::CConformanceStatisticsTaskHandler(const CConformanceTestCase& testCase, const QString& binaryFile, const QString& statisticsConfigFile, const QString& requestFile)
					: CConformanceTaskHandler(testCase, binaryFile, statisticsConfigFile), mRequestFile(requestFile) {
			}

			CConformanceStatisticsTaskHandler::~CConformanceStatisticsTaskHandler() {
			}

			CConformanceTask::TYPE CConformanceStatisticsTaskHandler::getTaskType() const {
				return mTestCase.mTask;
			}


			bool CConformanceStatisticsTaskHandler::prepareStatisticsFiles(const CConformanceTestCase& testCase, const QString& systemConfigPath, const QString& directoryPath, const QString& fileBase,
					QString& requestFilePath, QString& configFilePath, QString& errorMessage) {
				QDir directory(directoryPath);
				configFilePath = directory.absoluteFilePath(fileBase + "-statistics-config.xml");
				if (!writeStatisticsConfig(systemConfigPath, configFilePath, errorMessage)) {
					return false;
				}
				if (testCase.mTask == CConformanceTask::TYPE::OWLLINK) {
					requestFilePath = testCase.mOntologyFile;
					return true;
				}
				requestFilePath = directory.absoluteFilePath(fileBase + "-statistics-request.xml");
				return writeStatisticsRequest(testCase, requestFilePath, errorMessage);
			}


			bool CConformanceStatisticsTaskHandler::writeStatisticsRequest(const CConformanceTestCase& testCase, const QString& requestFilePath, QString& errorMessage) {
				QString queryElement;
				switch (testCase.mTask) {
					case CConformanceTask::TYPE::CONSISTENCY:
						queryElement = "IsKBSatisfiable";
						break;
					case CConformanceTask::TYPE::CLASS_CLASSIFICATION:
						queryElement = "GetSubClassHierarchy";
						break;
					case CConformanceTask::TYPE::CLASS_REALIZATION:
						queryElement = "Realize";
						break;
					default:
						errorMessage = QString("statistic bounds are not supported for task '%1'").arg(CConformanceTask::typeToString(testCase.mTask));
						return false;
				}
				QString kb("http://konclude.test/statistics-run");
				QFile file(requestFilePath);
				if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
					errorMessage = QString("cannot write the statistics request '%1'").arg(QFileInfo(requestFilePath).fileName());
					return false;
				}
				QTextStream stream(&file);
				stream.setCodec("UTF-8");
				stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
				stream << "<RequestMessage xmlns=\"http://www.owllink.org/owllink#\" xmlns:owl=\"http://www.w3.org/2002/07/owl#\">\n";
				stream << "\t<CreateKB kb=\"" << kb << "\"/>\n";
				stream << "\t<LoadOntologies kb=\"" << kb << "\"><OntologyIRI IRI=\"" << QUrl::fromLocalFile(testCase.mOntologyFile).toString(QUrl::FullyEncoded).toHtmlEscaped() << "\"/></LoadOntologies>\n";
				stream << "\t<" << queryElement << " kb=\"" << kb << "\"/>\n";
				stream << "</RequestMessage>\n";
				return true;
			}


			bool CConformanceStatisticsTaskHandler::writeStatisticsConfig(const QString& systemConfigPath, const QString& configFilePath, QString& errorMessage) {
				// the settings of the test's system configuration first, the statistics switches last so that they win
				QString settings;
				if (!systemConfigPath.isEmpty()) {
					QFile systemConfigFile(systemConfigPath);
					QDomDocument systemConfig;
					if (!systemConfigFile.open(QIODevice::ReadOnly) || !systemConfig.setContent(&systemConfigFile)) {
						errorMessage = QString("cannot read the system configuration '%1'").arg(QFileInfo(systemConfigPath).fileName());
						return false;
					}
					QDomNodeList setElements = systemConfig.documentElement().elementsByTagName("Set");
					for (int i = 0; i < setElements.count(); ++i) {
						QDomElement setElement = setElements.at(i).toElement();
						QString key = setElement.attribute("key");
						QString value = setElement.firstChildElement("Literal").text();
						settings += QString("\t<Set key='%1'><Literal>%2</Literal></Set>\n").arg(key.toHtmlEscaped()).arg(value.toHtmlEscaped());
					}
				}
				QStringList statisticsKeys;
				statisticsKeys << "Konclude.Query.Statistics.CollectStatistics" << "Konclude.Calculation.Precomputation.CollectProcessStatistics"
						<< "Konclude.Calculation.Classification.CollectProcessStatistics";
				for (const QString& key : statisticsKeys) {
					settings += QString("\t<Set key='%1'><Literal>true</Literal></Set>\n").arg(key);
				}
				settings += QString("\t<Set key='Konclude.Calculation.ProcessorCount'><Literal>1</Literal></Set>\n");

				QFile file(configFilePath);
				if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate | QIODevice::Text)) {
					errorMessage = QString("cannot write the statistics configuration '%1'").arg(QFileInfo(configFilePath).fileName());
					return false;
				}
				QTextStream stream(&file);
				stream.setCodec("UTF-8");
				stream << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
				stream << "<RequestMessage xmlns=\"http://www.owllink.org/owllink-xml#\">\n" << settings << "</RequestMessage>\n";
				return true;
			}


			QStringList CConformanceStatisticsTaskHandler::buildArguments(const QString& responseFilePath) {
				QStringList arguments;
				arguments << "owllinkfile" << "-i" << mRequestFile << "-o" << responseFilePath;
				appendConfigArgument(arguments);
				return arguments;
			}


			CConformanceTaskResult CConformanceStatisticsTaskHandler::interpretResponse(const QString& responseFilePath, const QString& logOutput) {
				Q_UNUSED(logOutput);
				CConformanceTaskResult result;
				QString responseText;
				if (!readTextFile(responseFilePath, responseText)) {
					result.mStatus = CConformanceTaskResult::STATUS::EXECUTION_ERROR;
					result.mExplanation = QString("no OWLlink response of the statistics run written to '%1'").arg(QFileInfo(responseFilePath).fileName());
					return result;
				}
				QString errorMessage;
				if (!parseStatistics(responseText, result.mStatistics, errorMessage)) {
					result.mStatus = CConformanceTaskResult::STATUS::EXECUTION_ERROR;
					result.mExplanation = errorMessage;
					return result;
				}
				result.mStatus = CConformanceTaskResult::STATUS::COMPLETED;
				result.mVerdict = CConformanceTask::VERDICT::POSITIVE;
				result.mMatched = true;
				return result;
			}


			bool CConformanceStatisticsTaskHandler::parseStatistics(const QString& responseText, QHash<QString, qint64>& statistics, QString& errorMessage) {
				statistics.clear();
				QDomDocument document;
				QString parseError;
				if (!document.setContent(responseText, &parseError)) {
					errorMessage = QString("the response of the statistics run is not parseable: %1").arg(parseError);
					return false;
				}
				QDomNodeList statisticElements = document.documentElement().elementsByTagName("CountedProcessStatistic");
				for (int i = 0; i < statisticElements.count(); ++i) {
					QDomElement statisticElement = statisticElements.at(i).toElement();
					QString name = statisticElement.attribute("statistic-name");
					bool valueOk = false;
					qint64 value = statisticElement.attribute("statistic-value").toLongLong(&valueOk);
					if (!name.isEmpty() && valueOk) {
						statistics[name] = statistics.value(name, 0) + value;
					}
				}
				if (statistics.isEmpty()) {
					errorMessage = QString("the response of the statistics run contains no processing statistics");
					return false;
				}
				return true;
			}


		}; // end namespace Conformance

	}; // end namespace Test

}; // end namespace Konclude
