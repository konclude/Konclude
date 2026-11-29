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

#ifndef KONCLUDE_TEST_CONFORMANCE_CCONFORMANCESTATISTICSTASKHANDLER_H
#define KONCLUDE_TEST_CONFORMANCE_CCONFORMANCESTATISTICSTASKHANDLER_H

// Namespace includes
#include <QHash>

#include "CConformanceTaskHandler.h"


namespace Konclude {

	namespace Test {

		namespace Conformance {

			/*!
			 *		\class		CConformanceStatisticsTaskHandler
			 *		\brief		Runs the reasoning task of a test once more as an OWLlink request with the query statistics
			 *					switched on and reads the processing statistics (CountedProcessStatistic elements of the
			 *					ResponseStatistics) from the response.
			 *
			 *					The runner uses it for tests with statistic bounds (kt:hasStatisticBound), after the regular
			 *					run has produced the right answer. The request is the test's own request for an OWLlink test,
			 *					otherwise it is generated: CreateKB, LoadOntologies with the test ontology, and the query of
			 *					the task (IsKBSatisfiable for consistency, GetSubClassHierarchy for classification, Realize for
			 *					realization). The configuration is the test's system configuration plus the switches that make
			 *					Konclude collect and report the statistics, with one calculation worker, so that the counts
			 *					do not depend on the scheduling of several workers. Statistics with the same name in several
			 *					responses are summed up.
			 */
			class CConformanceStatisticsTaskHandler : public CConformanceTaskHandler {
				// public methods
				public:
					CConformanceStatisticsTaskHandler(const CConformanceTestCase& testCase, const QString& binaryFile, const QString& statisticsConfigFile, const QString& requestFile);
					virtual ~CConformanceStatisticsTaskHandler();

					virtual CConformanceTask::TYPE getTaskType() const;

					//! Writes the request and the configuration of the statistics run into the directory. Returns false with an
					//! explanation when the task of the test cannot be run as an OWLlink request with statistics.
					static bool prepareStatisticsFiles(const CConformanceTestCase& testCase, const QString& systemConfigPath, const QString& directoryPath, const QString& fileBase,
							QString& requestFilePath, QString& configFilePath, QString& errorMessage);

					//! Reads every CountedProcessStatistic of the response, summing up the values of equal names.
					static bool parseStatistics(const QString& responseText, QHash<QString, qint64>& statistics, QString& errorMessage);

				// protected methods
				protected:
					virtual QStringList buildArguments(const QString& responseFilePath);
					virtual CConformanceTaskResult interpretResponse(const QString& responseFilePath, const QString& logOutput);

					static bool writeStatisticsRequest(const CConformanceTestCase& testCase, const QString& requestFilePath, QString& errorMessage);
					static bool writeStatisticsConfig(const QString& systemConfigPath, const QString& configFilePath, QString& errorMessage);

				// protected variables
				protected:
					QString mRequestFile;
			};

		}; // end namespace Conformance

	}; // end namespace Test

}; // end namespace Konclude

#endif // KONCLUDE_TEST_CONFORMANCE_CCONFORMANCESTATISTICSTASKHANDLER_H
