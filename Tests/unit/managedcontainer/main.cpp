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

/*
 * Unit tests of the memory management contract of the memory managed containers
 * (CQtManagedRestrictedModificationHash/Set/List/Map/SharingHash and the CPROCESS and CCACHING macros).
 *
 * The contract: a container that is created with a context allocates every node it inserts from the
 * memory manager of that context, also after it has been copied into another container, and it keeps
 * that manager when init() is called without a context. A container that loses its manager allocates
 * with malloc; inside the memory of a task such nodes are never released, because a task releases its
 * memory by returning its pools and not by destroying its containers (GitHub issue #42).
 *
 * The checks use an allocation manager that counts what the containers of a context allocate, so a
 * copy that falls back to malloc is visible as an allocation count that does not increase. The last
 * group reproduces the shape of a task - a container that is filled and then abandoned - and uses the
 * malloc counter of CMemoryAllocator (KONCLUDE_MEMORY_ALLOCATION_ACCOUNTING, see unit-tests.pro) to
 * show that a container created with a context never takes the malloc path.
 *
 * Build and run: cd Tests/unit && qmake unit-tests.pro && make -j && ./Release/KoncludeUnitTests
 * Exit code 0 = all checks passed, 1 = at least one failed.
 */

#include <QString>
#include <QSet>
#include <iostream>

#include "KoncludeSettings.h"
#include "Utilities/UtilitiesSettings.h"
#include "Utilities/Memory/CMemoryAllocationManager.h"
#include "Utilities/Memory/CMemoryAllocator.h"
#include "Utilities/Memory/CObjectAllocator.h"
#include "Utilities/Memory/CObjectParameterizingAllocator.h"
#include "Context/CContext.h"
#include "Context/CContextBase.h"
#include "Utilities/Container/ContainerSettings.h"
#include "Utilities/Container/CQtManagedRestrictedModificationHash.h"
#include "Utilities/Container/CQtManagedRestrictedModificationSet.h"
#include "Utilities/Container/CQtManagedRestrictedModificationList.h"
#include "Utilities/Container/CQtManagedRestrictedModificationMap.h"


using namespace Konclude;
using namespace Konclude::Utilities;
using namespace Konclude::Utilities::Memory;
using namespace Konclude::Utilities::Container;
using namespace Konclude::Context;


namespace {

	cint64 sCheckCount = 0;
	cint64 sFailureCount = 0;

	void check(bool passed, const QString& description) {
		++sCheckCount;
		if (!passed) {
			++sFailureCount;
			std::cout << "FAILED CHECK: " << description.toStdString() << std::endl;
		}
	}


	/*!
	 *	Allocation manager that counts the allocations of the containers of a context and can model the
	 *	memory of a task, whose blocks are not returned one by one but all together when the task ends.
	 */
	class CCountingMemoryAllocationManager : public CMemoryAllocationManager {
		public:
			CCountingMemoryAllocationManager(bool releaseSingleBlocks) {
				mReleaseSingleBlocks = releaseSingleBlocks;
				mAllocationCount = 0;
				mReleaseCount = 0;
			}

			virtual ~CCountingMemoryAllocationManager() {
				foreach (void* block, mBlocks) {
					qFreeAligned(block);
				}
				mBlocks.clear();
			}

			virtual void* allocate(size_t size) {
				++mAllocationCount;
				void* block = qMallocAligned(size, 8);
				mBlocks.insert(block);
				return block;
			}

			virtual CMemoryAllocationManager* release(void* address) {
				++mReleaseCount;
				if (mReleaseSingleBlocks) {
					mBlocks.remove(address);
					qFreeAligned(address);
				}
				return this;
			}

			virtual void* allocateAligned(size_t size, int alignment) {
				++mAllocationCount;
				void* block = qMallocAligned(size, alignment > 0 ? alignment : 8);
				mBlocks.insert(block);
				return block;
			}

			cint64 getAllocationCount() {
				return mAllocationCount;
			}

			cint64 getReleaseCount() {
				return mReleaseCount;
			}

		protected:
			bool mReleaseSingleBlocks;
			cint64 mAllocationCount;
			cint64 mReleaseCount;
			QSet<void*> mBlocks;
	};


	void testHashCopy(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationHash<cint64,cint64> source(context);
		source.insert(1,10);
		source.insert(2,20);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		{
			CQtManagedRestrictedModificationHash<cint64,cint64> copy(context);
			copy.init(source);
			copy.insert(3,30);
			check(copy.size() == 3 && copy.value(1) == 10 && copy.value(2) == 20 && copy.value(3) == 30,
				QString("hash: 'copy.init(source)' copies the entries of the source"));
			check(memMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("hash: the nodes of 'copy.init(source)' (without context argument) are allocated from the memory manager of the context"));
		}
	}

	void testHashPointerCopy(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationHash<cint64,cint64> source(context);
		source.insert(1,10);
		source.insert(2,20);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		{
			CQtManagedRestrictedModificationHash<cint64,cint64> copy(context);
			copy.init(&source);
			copy.insert(3,30);
			check(copy.size() == 3 && copy.value(1) == 10 && copy.value(3) == 30,
				QString("hash: 'copy.init(&source)' copies the entries of the source"));
			check(memMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("hash: the nodes of 'copy.init(&source)' (without context argument) are allocated from the memory manager of the context"));
		}
	}

	void testHashReset(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationHash<cint64,cint64> hash(context);
		hash.insert(1,10);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		hash.init();
		hash.insert(2,20);
		check(hash.size() == 1 && hash.value(2) == 20,
			QString("hash: 'init()' without arguments clears the entries of the hash"));
		check(memMan->getAllocationCount() > allocationCountBeforeInsert,
			QString("hash: an insert after 'init()' without arguments is allocated from the memory manager of the context"));
	}

	void testSetCopy(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationSet<cint64> source(context);
		source.insert(1);
		source.insert(2);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		{
			CQtManagedRestrictedModificationSet<cint64> copy(context);
			copy.init(source);
			copy.insert(3);
			check(copy.size() == 3 && copy.contains(1) && copy.contains(2) && copy.contains(3),
				QString("set: 'copy.init(source)' copies the entries of the source"));
			check(memMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("set: the nodes of 'copy.init(source)' (without context argument) are allocated from the memory manager of the context"));
		}
	}

	void testSetCopyIntoOtherContext(CContext* otherContext, CCountingMemoryAllocationManager* otherMemMan) {
		CQtManagedRestrictedModificationSet<cint64> source(otherContext);
		source.insert(1);
		cint64 allocationCountBeforeInsert = otherMemMan->getAllocationCount();
		{
			// a set without a context of its own: only the context passed to init() can provide the memory manager
			CQtManagedRestrictedModificationSet<cint64> copy;
			copy.init(source, otherContext);
			copy.insert(2);
			check(copy.size() == 2 && copy.contains(1) && copy.contains(2),
				QString("set: 'copy.init(source, context)' copies the entries of the source"));
			check(otherMemMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("set: the nodes of 'copy.init(source, context)' are allocated from the memory manager of the passed context"));
		}
	}

	void testListCopy(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationList<cint64> source(context);
		source.append(1);
		source.append(2);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		{
			CQtManagedRestrictedModificationList<cint64> copy(context);
			copy.init(source);
			copy.append(3);
			check(copy.count() == 3 && copy.at(0) == 1 && copy.at(1) == 2 && copy.at(2) == 3,
				QString("list: 'copy.init(source)' copies the entries of the source"));
			check(memMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("list: the nodes of 'copy.init(source)' (without context argument) are allocated from the memory manager of the context"));
		}
	}

	void testListPointerCopy(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationList<cint64> source(context);
		source.append(1);
		source.append(2);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		{
			CQtManagedRestrictedModificationList<cint64> copy(context);
			copy.init(&source);
			copy.append(3);
			check(copy.count() == 3 && copy.at(0) == 1 && copy.at(2) == 3,
				QString("list: 'copy.init(&source)' copies the entries of the source instead of clearing the copy"));
			check(memMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("list: the nodes of 'copy.init(&source)' (without context argument) are allocated from the memory manager of the context"));
		}
	}

	void testListPointerReset(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationList<cint64> list(context);
		list.append(1);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		list.init((CQtManagedRestrictedModificationList<cint64>*)nullptr);
		check(list.isEmpty(),
			QString("list: 'init(pointer)' with a null pointer clears the entries of the list"));
		list.append(2);
		check(list.count() == 1 && list.at(0) == 2,
			QString("list: the list is still usable after 'init(pointer)' with a null pointer"));
		check(memMan->getAllocationCount() > allocationCountBeforeInsert,
			QString("list: an append after 'init(pointer)' with a null pointer is allocated from the memory manager of the context"));
	}

	void testMapCopy(CContext* context, CCountingMemoryAllocationManager* memMan) {
		CQtManagedRestrictedModificationMap<cint64,cint64> source(context);
		source.insert(1,10);
		source.insert(2,20);
		cint64 allocationCountBeforeInsert = memMan->getAllocationCount();
		{
			CQtManagedRestrictedModificationMap<cint64,cint64> copy(context);
			copy.init(source);
			copy.insert(3,30);
			check(copy.size() == 3 && copy.value(1) == 10 && copy.value(2) == 20 && copy.value(3) == 30,
				QString("map: 'copy.init(source)' copies the entries of the source"));
			check(memMan->getAllocationCount() > allocationCountBeforeInsert,
				QString("map: the nodes of 'copy.init(source)' (without context argument) are allocated from the memory manager of the context"));
		}
	}


	/*!
	 *	The shape of a task: a container that is allocated from the memory of a context, filled and then
	 *	abandoned, because a task releases its memory by dropping its pools and not by destroying its
	 *	containers. With the context it must allocate from the manager (no unmanaged allocation at all);
	 *	without it the nodes are malloc'd and would leak, which is what the negative control shows.
	 */
	void testAbandonedTaskContainer(CContext* context, CMemoryAllocationManager* memMan) {
		CMemoryAllocator::resetUnmanagedAllocationCount();
		CQtManagedRestrictedModificationHash<cint64,cint64>* taskHash =
			CObjectParameterizingAllocator< CQtManagedRestrictedModificationHash<cint64,cint64>, CContext* >
				::allocateAndConstructAndParameterize(memMan, context);
		for (cint64 i = 0; i < 100; ++i) {
			taskHash->insert(i, i * 2);
		}
		check(CMemoryAllocator::getUnmanagedAllocationCount() == 0,
			QString("task container: a container created with a context allocates all its nodes from the memory manager of the context (no malloc)"));

		CMemoryAllocator::resetUnmanagedAllocationCount();
		CQtManagedRestrictedModificationHash<cint64,cint64>* unmanagedHash =
			CObjectAllocator< CQtManagedRestrictedModificationHash<cint64,cint64> >::allocateAndConstruct(memMan);
		for (cint64 i = 0; i < 100; ++i) {
			unmanagedHash->insert(i, i * 2);
		}
		check(CMemoryAllocator::getUnmanagedAllocationCount() > 0,
			QString("task container: a container created without a context allocates with malloc, which is the leak the check detects"));
	}

}


int main(int argc, char* argv[]) {
	std::cout << "Managed container memory tests" << std::endl;

	CCountingMemoryAllocationManager* memMan = new CCountingMemoryAllocationManager(true);
	CContextBase* context = new CContextBase(memMan);

	CCountingMemoryAllocationManager* otherMemMan = new CCountingMemoryAllocationManager(true);
	CContextBase* otherContext = new CContextBase(otherMemMan);

	// the manager of the abandoned task container does not free single blocks, like the pools of a task
	CCountingMemoryAllocationManager* taskMemMan = new CCountingMemoryAllocationManager(false);
	CContextBase* taskContext = new CContextBase(taskMemMan);

	testHashCopy(context, memMan);
	testHashPointerCopy(context, memMan);
	testHashReset(context, memMan);
	testSetCopy(context, memMan);
	testSetCopyIntoOtherContext(otherContext, otherMemMan);
	testListCopy(context, memMan);
	testListPointerCopy(context, memMan);
	testListPointerReset(context, memMan);
	testMapCopy(context, memMan);
	testAbandonedTaskContainer(taskContext, taskMemMan);

	delete context;
	delete memMan;
	delete otherContext;
	delete otherMemMan;
	delete taskContext;
	delete taskMemMan;

	std::cout << "Managed container memory tests: " << sCheckCount << " checks, " << sFailureCount << " failed" << std::endl;
	return sFailureCount == 0 ? 0 : 1;
}
