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

#ifndef KONCLUDE_TEST_CONFORMANCE_CCONFORMANCERUNINFO_H
#define KONCLUDE_TEST_CONFORMANCE_CCONFORMANCERUNINFO_H

// Libraries includes
#include <QString>
#include <QDateTime>


namespace Konclude {

	namespace Test {

		namespace Conformance {

			/*!
			 *		\class		CConformanceRunInfo
			 *		\brief		What a result ontology records about the conformance run
			 *					itself (the kt:ConformanceRun individual): when it started,
			 *					which reasoner version it checked and which input directory
			 *					it read.
			 */
			class CConformanceRunInfo {
				// public variables
				public:
					QDateTime mStartTime;          // start of the run (UTC)
					QString mReasonerVersion;      // version of the checked Konclude binary's code base
					QString mInputDirectory;       // absolute input directory of the control ontologies
			};

		}; // end namespace Conformance

	}; // end namespace Test

}; // end namespace Konclude

#endif // KONCLUDE_TEST_CONFORMANCE_CCONFORMANCERUNINFO_H
