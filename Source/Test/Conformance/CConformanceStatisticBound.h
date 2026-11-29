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

#ifndef KONCLUDE_TEST_CONFORMANCE_CCONFORMANCESTATISTICBOUND_H
#define KONCLUDE_TEST_CONFORMANCE_CCONFORMANCESTATISTICBOUND_H

// Libraries includes
#include <QString>


namespace Konclude {

	namespace Test {

		namespace Conformance {

			/*!
			 *		\class		CConformanceStatisticBound
			 *		\brief		A bound on a processing statistic of a test, read from a *.kt.owl.xml control ontology.
			 *
			 *					A test links bound individuals with kt:hasStatisticBound; a bound names the statistic
			 *					(kt:statisticName, a name of a CountedProcessStatistic of the OWLlink response statistics,
			 *					e.g. "task-creation-count") and gives kt:statisticMaximum and/or kt:statisticMinimum. A test
			 *					with bounds passes only when its answer is right and every statistic is within its bounds.
			 */
			class CConformanceStatisticBound {
				public:
					CConformanceStatisticBound();

					//! True when the value is within the minimum and the maximum (both inclusive).
					bool isSatisfiedBy(qint64 value) const;

					//! The bound as text for reports, e.g. "task-creation-count <= 6000".
					QString describe() const;

				public:
					QString mId;                // IRI/name of the bound individual
					QString mStatisticName;     // kt:statisticName
					bool mHasMinimum;           // whether kt:statisticMinimum is given
					qint64 mMinimum;
					bool mHasMaximum;           // whether kt:statisticMaximum is given
					qint64 mMaximum;
					QString mDescription;       // why the bound holds (kt:description)
			};


			inline CConformanceStatisticBound::CConformanceStatisticBound()
					: mHasMinimum(false), mMinimum(0), mHasMaximum(false), mMaximum(0) {
			}

			inline bool CConformanceStatisticBound::isSatisfiedBy(qint64 value) const {
				if (mHasMinimum && value < mMinimum) {
					return false;
				}
				if (mHasMaximum && value > mMaximum) {
					return false;
				}
				return true;
			}

			inline QString CConformanceStatisticBound::describe() const {
				if (mHasMinimum && mHasMaximum) {
					return QString("%1 <= %2 <= %3").arg(mMinimum).arg(mStatisticName).arg(mMaximum);
				}
				if (mHasMaximum) {
					return QString("%1 <= %2").arg(mStatisticName).arg(mMaximum);
				}
				if (mHasMinimum) {
					return QString("%1 >= %2").arg(mStatisticName).arg(mMinimum);
				}
				return mStatisticName;
			}

		}; // end namespace Conformance

	}; // end namespace Test

}; // end namespace Konclude

#endif // KONCLUDE_TEST_CONFORMANCE_CCONFORMANCESTATISTICBOUND_H
