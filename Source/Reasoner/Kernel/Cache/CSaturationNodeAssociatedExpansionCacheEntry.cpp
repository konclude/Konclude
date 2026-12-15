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

#include "CSaturationNodeAssociatedExpansionCacheEntry.h"

#include <atomic>


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Cache {


				CSaturationNodeAssociatedExpansionCacheEntry::CSaturationNodeAssociatedExpansionCacheEntry(CSaturationNodeAssociatedExpansionCacheContext* context) : mContext(context) {
				}


				CSaturationNodeAssociatedExpansionCacheEntry* CSaturationNodeAssociatedExpansionCacheEntry::initCacheEntry(CIndividualSaturationProcessNode* saturationNode, cint64 remainingAllowedNonDetExpansionCount) {
					mSaturationNode = saturationNode;
					mNondetExpansionLinker = nullptr;
					mDetExpansion = nullptr;
					mRemainingAllowedNonDetExpansionCount = remainingAllowedNonDetExpansionCount;
					return this;
				}


				CIndividualSaturationProcessNode* CSaturationNodeAssociatedExpansionCacheEntry::getSaturationIndividualNode() {
					return mSaturationNode;
				}


				CSaturationNodeAssociatedDeterministicConceptExpansion* CSaturationNodeAssociatedExpansionCacheEntry::getDeterministicConceptExpansion() {
					CSaturationNodeAssociatedDeterministicConceptExpansion* detExpansion = mDetExpansion;
					// published by the cache thread with a release fence (GitHub issue #43)
					std::atomic_thread_fence(std::memory_order_acquire);
					return detExpansion;
				}

				bool CSaturationNodeAssociatedExpansionCacheEntry::hasDeterministicConceptExpansion() {
					return mDetExpansion != nullptr;
				}


				CSaturationNodeAssociatedNondeterministicConceptExpansion* CSaturationNodeAssociatedExpansionCacheEntry::getNondeterministicConceptExpansionLinker() {
					CSaturationNodeAssociatedNondeterministicConceptExpansion* nondetExpansionLinker = mNondetExpansionLinker;
					// published by the cache thread with a release fence (GitHub issue #43)
					std::atomic_thread_fence(std::memory_order_acquire);
					return nondetExpansionLinker;
				}


				CSaturationNodeAssociatedExpansionCacheEntry* CSaturationNodeAssociatedExpansionCacheEntry::setDeterministicConceptExpansion(CSaturationNodeAssociatedDeterministicConceptExpansion* detConceptExpansion) {
					// everything reachable from the published data has to be visible before the pointer (GitHub issue #43)
					std::atomic_thread_fence(std::memory_order_release);
					mDetExpansion = detConceptExpansion;
					return this;
				}

				CSaturationNodeAssociatedExpansionCacheEntry* CSaturationNodeAssociatedExpansionCacheEntry::addNondeterministicConceptExpansion(CSaturationNodeAssociatedNondeterministicConceptExpansion* nondetConceptExpansion) {
					nondetConceptExpansion = nondetConceptExpansion->append(mNondetExpansionLinker);
					// everything reachable from the published data has to be visible before the pointer (GitHub issue #43)
					std::atomic_thread_fence(std::memory_order_release);
					mNondetExpansionLinker = nondetConceptExpansion;
					return this;
				}


				cint64 CSaturationNodeAssociatedExpansionCacheEntry::getRemainingAllowedNondeterministicExpansionCount() {
					return mRemainingAllowedNonDetExpansionCount;
				}


				bool CSaturationNodeAssociatedExpansionCacheEntry::areMoreNondeterministicExpansionAllowed() {
					return mRemainingAllowedNonDetExpansionCount > 0;
				}

				CSaturationNodeAssociatedExpansionCacheEntry* CSaturationNodeAssociatedExpansionCacheEntry::decRemainingAllowedNondeterministicExpansionCount(cint64 decCount) {
					if (mRemainingAllowedNonDetExpansionCount > 0) {
						mRemainingAllowedNonDetExpansionCount -= decCount;
					}
					return this;
				}


			}; // end namespace Cache

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
