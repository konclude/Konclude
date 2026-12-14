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

#include "CSignatureSatisfiableExpanderCacheEntry.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Cache {


				CSignatureSatisfiableExpanderCacheEntry::CSignatureSatisfiableExpanderCacheEntry(CSignatureSatisfiableExpanderCacheContext* context) : mContext(context) {
					mDetExpandValueLinker.store(nullptr, std::memory_order_relaxed);
					mLastDetExpandValueLinker = nullptr;
					mExpandBranchedLinker.store(nullptr, std::memory_order_relaxed);
					mTagExpanderCacheValueHash.store(nullptr, std::memory_order_relaxed);
					mDetExpandCount.store(0, std::memory_order_relaxed);
					mSatisfiable.store(false, std::memory_order_relaxed);
					mSatisfiableWithoutBranchedConcept.store(false, std::memory_order_relaxed);
					mMultipleExpanded = false;
				}



				CSignatureSatisfiableExpanderCacheEntry* CSignatureSatisfiableExpanderCacheEntry::appendExpanderCacheValueLinker(CExpanderCacheValueLinker* linker) {
					if (!linker) {
						return this;
					}
					cint64 appendedCount = 0;
					CExpanderCacheValueLinker* lastLinker = nullptr;
					for (CExpanderCacheValueLinker* linkerIt = linker; linkerIt; linkerIt = linkerIt->getNext()) {
						++appendedCount;
						lastLinker = linkerIt;
					}
					if (!mLastDetExpandValueLinker) {
						mDetExpandValueLinker.store(linker, std::memory_order_release);
					} else {
						// readers may already traverse the list, the new values must be visible before the link to them
						std::atomic_thread_fence(std::memory_order_release);
						mLastDetExpandValueLinker->setNext(linker);
					}
					mLastDetExpandValueLinker = lastLinker;
					// the count is raised after the values are linked, a reader never sees more values counted than linked
					mDetExpandCount.fetch_add(appendedCount, std::memory_order_release);
					return this;
				}


				CExpanderCacheValueLinker* CSignatureSatisfiableExpanderCacheEntry::getExpanderCacheValueLinker() {
					return mDetExpandValueLinker.load(std::memory_order_acquire);
				}


				
				CSignatureSatisfiableExpanderCacheEntry* CSignatureSatisfiableExpanderCacheEntry::appendExpanderBranchedLinker(CExpanderBranchedLinker* linker) {
					CExpanderBranchedLinker* prevLinker = mExpandBranchedLinker.load(std::memory_order_relaxed);
					if (prevLinker) {
						linker = linker->append(prevLinker);
					}
					mExpandBranchedLinker.store(linker, std::memory_order_release);
					return this;
				}


				CExpanderBranchedLinker* CSignatureSatisfiableExpanderCacheEntry::getExpanderBranchedLinker() {
					return mExpandBranchedLinker.load(std::memory_order_acquire);
				}

				CCACHINGHASH<cint64,CExpanderCacheValueLinker*>* CSignatureSatisfiableExpanderCacheEntry::getTagExpanderCacheValueHash() {
					return mTagExpanderCacheValueHash.load(std::memory_order_acquire);
				}


				CSignatureSatisfiableExpanderCacheEntry* CSignatureSatisfiableExpanderCacheEntry::setTagExpanderCacheValueHash(CCACHINGHASH<cint64,CExpanderCacheValueLinker*>* hash) {
					mTagExpanderCacheValueHash.store(hash, std::memory_order_release);
					return this;
				}


				cint64 CSignatureSatisfiableExpanderCacheEntry::getExpanderCacheValueCount() {
					return mDetExpandCount.load(std::memory_order_acquire);
				}

				bool CSignatureSatisfiableExpanderCacheEntry::isSatisfiable() {
					return mSatisfiable.load(std::memory_order_acquire);
				}

				CSignatureSatisfiableExpanderCacheEntry* CSignatureSatisfiableExpanderCacheEntry::setSatisfiable(bool satisfiable) {
					mSatisfiable.store(satisfiable, std::memory_order_release);
					return this;
				}


				bool CSignatureSatisfiableExpanderCacheEntry::isSatisfiableWithoutBranchedConcepts() {
					return mSatisfiableWithoutBranchedConcept.load(std::memory_order_acquire);
				}

				CSignatureSatisfiableExpanderCacheEntry* CSignatureSatisfiableExpanderCacheEntry::setSatisfiableWithoutBranchedConcepts(bool sat) {
					mSatisfiableWithoutBranchedConcept.store(sat, std::memory_order_release);
					return this;
				}

				bool CSignatureSatisfiableExpanderCacheEntry::hasMultipleExpanded() {
					return mMultipleExpanded;
				}

				CSignatureSatisfiableExpanderCacheEntry* CSignatureSatisfiableExpanderCacheEntry::setMultipleExpanded(bool expanded) {
					mMultipleExpanded = expanded;
					return this;
				}


			}; // end namespace Cache

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
