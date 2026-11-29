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

#ifndef KONCLUDE_UTILITIES_MEMORY_CMEMORYALLOCATOR_H
#define KONCLUDE_UTILITIES_MEMORY_CMEMORYALLOCATOR_H

// Library includes
#include <QtGlobal>
#ifdef KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING
#include <QAtomicInteger>
#endif

// Namespace includes
#include "MemorySettings.h"
#include "CMemoryAllocationManager.h"

// Other includes


// Logger includes
#include "Logger/CLogger.h"

using namespace std;

namespace Konclude {

	namespace Utilities {

		namespace Memory {


			/*! 
			 *
			 *		\class		CMemoryAllocator
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		TODO
			 *
			 */
			class CMemoryAllocator {
				// public methods
				public:
					//! Constructor
					CMemoryAllocator() {
					}

					//! Destructor
					virtual ~CMemoryAllocator() {
					}


#ifdef KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING
					//! Counting of the allocations that had to fall back to malloc because no memory manager was given.
					//! It is compiled in only for the unit tests (see Tests/unit/unit-tests.pro): a container that was
					//! created with a context must never raise it, because the nodes of a container that gets no memory
					//! manager are allocated with malloc and, inside the memory pools of a task, are never released.
					static inline QAtomicInteger<qint64>* unmanagedAllocationCounter() {
						static QAtomicInteger<qint64> sUnmanagedAllocationCounter(0);
						return &sUnmanagedAllocationCounter;
					}

					static inline void resetUnmanagedAllocationCount() {
						unmanagedAllocationCounter()->storeRelease(0);
					}

					static inline qint64 getUnmanagedAllocationCount() {
						return unmanagedAllocationCounter()->loadAcquire();
					}
#endif

					static inline void* allocateMemory(CMemoryAllocationManager* memoryAllocatorManager, size_t memorySize) {
						void* memAddr = 0;
						if (memoryAllocatorManager) {
							memAddr = memoryAllocatorManager->allocate(memorySize);
						} else {
                            memAddr = qMallocAligned(memorySize,0);
#ifdef KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING
							unmanagedAllocationCounter()->fetchAndAddRelaxed(1);
#endif
						}
						return memAddr;
					}

					static inline void* reallocateMemory(void* memAddr, CMemoryAllocationManager* memoryAllocatorManager, size_t prevMemorySize, size_t newMemorySize) {
						void* newMemAddr = 0;
						if (memoryAllocatorManager) {
							newMemAddr = memoryAllocatorManager->allocate(newMemorySize);
							::memcpy(newMemAddr,memAddr,prevMemorySize);
							memoryAllocatorManager->release(memAddr);
						} else {
                            newMemAddr = qReallocAligned(memAddr,newMemorySize,prevMemorySize,0);
#ifdef KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING
							unmanagedAllocationCounter()->fetchAndAddRelaxed(1);
#endif
						}
						return newMemAddr;
					}


					static inline void* allocateAlignedMemory(CMemoryAllocationManager* memoryAllocatorManager, size_t memorySize, cint alignment) {
						void* memAddr = 0;
						if (memoryAllocatorManager) {
							memAddr = memoryAllocatorManager->allocateAligned(memorySize,alignment);
						} else {
							memAddr = qMallocAligned(memorySize,alignment);
#ifdef KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING
							unmanagedAllocationCounter()->fetchAndAddRelaxed(1);
#endif
						}
						return memAddr;
					}

					static inline void releaseMemory(void* memAddr, CMemoryAllocationManager* memoryAllocatorManager) {
						if (memoryAllocatorManager) {
							memoryAllocatorManager->release(memAddr);
						} else {
                            qFreeAligned(memAddr);
						}
					}

					static inline void releaseAlignedMemory(void* memAddr, CMemoryAllocationManager* memoryAllocatorManager) {
						if (memoryAllocatorManager) {
							memoryAllocatorManager->release(memAddr);
						} else {
							qFreeAligned(memAddr);
						}
					}
				// protected methods
				protected:

				// protected variables
				protected:

				// private methods
				private:

				// private variables
				private:
			};


		}; // end namespace Memory

	}; // end namespace Utilities

}; // end namespace Konclude


#endif // KONCLUDE_UTILITIES_MEMORY_CMEMORYALLOCATOR_H
