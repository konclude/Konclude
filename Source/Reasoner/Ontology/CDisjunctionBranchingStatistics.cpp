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

#include "CDisjunctionBranchingStatistics.h"


namespace Konclude {

	namespace Reasoner {

		namespace Ontology {


			CDisjunctionBranchingStatistics::CDisjunctionBranchingStatistics() {
				initDisjunctionBranchingStatistics();
			}


			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::initDisjunctionBranchingStatistics() {
				mDisjunctBranchingStatistics = nullptr;
				mExpandedCount.store(0, std::memory_order_relaxed);
				mClashesFullyInvolvedCount.store(0, std::memory_order_relaxed);
				mClashesPartiallyInvolvedCount.store(0, std::memory_order_relaxed);
				mSatisfiableOccurrenceCount.store(0, std::memory_order_relaxed);
				for (cint64 i = 0; i < CACHEDMODELPREFERENCEPURPOSECOUNT; ++i) {
					mCachedModelPreferenceHitCount[i].store(0, std::memory_order_relaxed);
					mCachedModelPreferenceMissCount[i].store(0, std::memory_order_relaxed);
				}
				return this;
			}



			cint64 CDisjunctionBranchingStatistics::getExpandedCount() {
				return mExpandedCount.load(std::memory_order_relaxed);
			}

			cint64 CDisjunctionBranchingStatistics::getClashFullyInvolvedCount() {
				return mClashesFullyInvolvedCount.load(std::memory_order_relaxed);
			}

			cint64 CDisjunctionBranchingStatistics::getClashPartiallyInvolvedCount() {
				return mClashesPartiallyInvolvedCount.load(std::memory_order_relaxed);
			}

			cint64 CDisjunctionBranchingStatistics::getSatisfiableOccurrenceCount() {
				return mSatisfiableOccurrenceCount.load(std::memory_order_relaxed);
			}



			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::setExpandedCount(cint64 count) {
				mExpandedCount.store(count, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::setClashFullyInvolvedCount(cint64 count) {
				mClashesFullyInvolvedCount.store(count, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::setClashPartiallyInvolvedCount(cint64 count) {
				mClashesPartiallyInvolvedCount.store(count, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::setSatisfiableOccurrenceCount(cint64 count) {
				mSatisfiableOccurrenceCount.store(count, std::memory_order_relaxed);
				return this;
			}



			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::incExpandedCount(cint64 incCount) {
				mExpandedCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::incClashFullyInvolvedCount(cint64 incCount) {
				mClashesFullyInvolvedCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::incClashPartiallyInvolvedCount(cint64 incCount) {
				mClashesPartiallyInvolvedCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::incSatisfiableOccurrenceCount(cint64 incCount) {
				mSatisfiableOccurrenceCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}



			cint64 CDisjunctionBranchingStatistics::getCachedModelPreferenceSlot(cint64 purpose) {
				if (purpose < 0 || purpose >= CACHEDMODELPREFERENCEPURPOSECOUNT) {
					return CACHEDMODELPREFERENCEPURPOSECOUNT - 1;
				}
				return purpose;
			}

			cint64 CDisjunctionBranchingStatistics::getCachedModelPreferenceHitCount(cint64 purpose) {
				return mCachedModelPreferenceHitCount[getCachedModelPreferenceSlot(purpose)].load(std::memory_order_relaxed);
			}

			cint64 CDisjunctionBranchingStatistics::getCachedModelPreferenceMissCount(cint64 purpose) {
				return mCachedModelPreferenceMissCount[getCachedModelPreferenceSlot(purpose)].load(std::memory_order_relaxed);
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::incCachedModelPreferenceHitCount(cint64 purpose, cint64 incCount) {
				mCachedModelPreferenceHitCount[getCachedModelPreferenceSlot(purpose)].fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::incCachedModelPreferenceMissCount(cint64 purpose, cint64 incCount) {
				mCachedModelPreferenceMissCount[getCachedModelPreferenceSlot(purpose)].fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}



			double CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset() {
				return getBranchingDifficultyPriorityOffset(getExpandedCount(), getClashPartiallyInvolvedCount(), getClashFullyInvolvedCount());
			}


			double CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(cint64 expandedCount, cint64 clashPartiallyInvolvedCount, cint64 clashFullyInvolvedCount) {
				cint64 clashCount = qMax(clashPartiallyInvolvedCount, (cint64)0) + qMax(clashFullyInvolvedCount, (cint64)0);
				double clashesPerBranchPoint = clashCount / (double)(qMax(expandedCount, (cint64)0) + 2);
				return 0.4 * qMin(clashesPerBranchPoint, 1.0);
			}


			double CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(cint64 purpose) {
				return getCachedModelPreferenceReliability(getCachedModelPreferenceHitCount(purpose), getCachedModelPreferenceMissCount(purpose));
			}


			double CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(cint64 hitCount, cint64 missCount) {
				hitCount = qMax(hitCount, (cint64)0);
				missCount = qMax(missCount, (cint64)0);
				return (hitCount + 4) / (double)(hitCount + missCount + 4);
			}



			CDisjunctBranchingStatistics* CDisjunctionBranchingStatistics::getDisjunctBranchingStatistics() {
				return mDisjunctBranchingStatistics;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::addDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchingStatistics) {
				if (disjunctBranchingStatistics) {
					mDisjunctBranchingStatistics = mDisjunctBranchingStatistics->append(disjunctBranchingStatistics);
				}
				return this;
			}

			CDisjunctionBranchingStatistics* CDisjunctionBranchingStatistics::setDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchingStatistics) {
				mDisjunctBranchingStatistics = disjunctBranchingStatistics;
				return this;
			}


		}; // end namespace Ontology


	}; // end namespace Reasoner

}; // end namespace Konclude
