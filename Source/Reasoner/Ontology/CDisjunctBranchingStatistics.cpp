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

#include "CDisjunctBranchingStatistics.h"


namespace Konclude {

	namespace Reasoner {

		namespace Ontology {


			CDisjunctBranchingStatistics::CDisjunctBranchingStatistics() {
				mExpandedCount.store(0, std::memory_order_relaxed);
				mClashesInvolvedCount.store(0, std::memory_order_relaxed);
				mSatisfiableOccurrenceCount.store(0, std::memory_order_relaxed);
				setData(nullptr);
			}


			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::initDisjunctBranchingStatistics(CSortedNegLinker<CConcept*>* disjunctLinker) {
				mExpandedCount.store(0, std::memory_order_relaxed);
				mClashesInvolvedCount.store(0, std::memory_order_relaxed);
				mSatisfiableOccurrenceCount.store(0, std::memory_order_relaxed);
				setData(disjunctLinker);
				return this;
			}

			CSortedNegLinker<CConcept*>* CDisjunctBranchingStatistics::getDisjunctLinker() {
				return getData();
			}



			cint64 CDisjunctBranchingStatistics::getExpandedCount() {
				return mExpandedCount.load(std::memory_order_relaxed);
			}

			cint64 CDisjunctBranchingStatistics::getClashInvolvedCount() {
				return mClashesInvolvedCount.load(std::memory_order_relaxed);
			}

			cint64 CDisjunctBranchingStatistics::getSatisfiableOccurrenceCount() {
				return mSatisfiableOccurrenceCount.load(std::memory_order_relaxed);
			}



			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::setExpandedCount(cint64 count) {
				mExpandedCount.store(count, std::memory_order_relaxed);
				return this;
			}

			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::setClashInvolvedCount(cint64 count) {
				mClashesInvolvedCount.store(count, std::memory_order_relaxed);
				return this;
			}

			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::setSatisfiableOccurrenceCount(cint64 count) {
				mSatisfiableOccurrenceCount.store(count, std::memory_order_relaxed);
				return this;
			}



			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::incExpandedCount(cint64 incCount) {
				mExpandedCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}

			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::incClashInvolvedCount(cint64 incCount) {
				mClashesInvolvedCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}

			CDisjunctBranchingStatistics* CDisjunctBranchingStatistics::incSatisfiableOccurrenceCount(cint64 incCount) {
				mSatisfiableOccurrenceCount.fetch_add(incCount, std::memory_order_relaxed);
				return this;
			}


			double CDisjunctBranchingStatistics::getLearnedPriorityOffset() {
				return getLearnedPriorityOffset(getExpandedCount(), getClashInvolvedCount(), getSatisfiableOccurrenceCount());
			}


			double CDisjunctBranchingStatistics::getLearnedPriorityOffset(cint64 expandedCount, cint64 clashInvolvedCount, cint64 satisfiableOccurrenceCount) {
				// each clash and each model also counts as an expansion; the counters are updated without a common lock, so a reader
				// can see a clash or satisfiable count that is ahead of the expanded count, the sample size is at least their sum
				cint64 sampleCount = qMax(expandedCount, clashInvolvedCount + satisfiableOccurrenceCount);
				double satisfiableRate = (satisfiableOccurrenceCount + 1) / (double)(sampleCount + 2);
				double clashRate = (clashInvolvedCount + 1) / (double)(sampleCount + 2);
				return (satisfiableRate - clashRate) / 10.;
			}


			double CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(cint64 branchNumber, cint64 branchCount) {
				if (branchCount <= 0 || branchNumber <= 0) {
					return 0.;
				}
				return -qMin(branchNumber, branchCount) / (100. * (branchCount + 1));
			}


		}; // end namespace Ontology


	}; // end namespace Reasoner

}; // end namespace Konclude
