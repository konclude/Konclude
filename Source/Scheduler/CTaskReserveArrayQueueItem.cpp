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

#include "CTaskReserveArrayQueueItem.h"


namespace Konclude {

	namespace Scheduler {



		CTaskReserveArrayQueueItem::CTaskReserveArrayQueueItem() : CLinkerBase<CTaskReserveArrayQueueItem*,CTaskReserveArrayQueueItem>(this) {
		}

		CTask* CTaskReserveArrayQueueItem::tryGetTask() {
			// acquire: pairs with the release in trySetTask, the task's data written by the adding thread is visible
			CTask* task = mTaskPointer.fetchAndStoreAcquire(nullptr);
			return task;
		}

		bool CTaskReserveArrayQueueItem::trySetTask(CTask* task) {
			bool taskSet = false;
			// release: another processor thread may take the task, everything written into it has to be visible first
			taskSet = mTaskPointer.testAndSetRelease(nullptr,task);
			return taskSet;
		}

		bool CTaskReserveArrayQueueItem::setTask(CTask* task) {
			mTaskPointer.storeRelease(task);
			return true;
		}


	}; // end namespace Scheduler

}; // end namespace Konclude
