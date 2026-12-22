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

#ifndef KONCLUDE_CONCURRENT_CCONCURRENTTASKSCHEDULER_H
#define KONCLUDE_CONCURRENT_CCONCURRENTTASKSCHEDULER_H

// Library includes
#include <QtConcurrent>


// Namespace includes
#include "ConcurrentSettings.h"

// Other includes


// Logger includes
#include "Logger/CLogger.h"


namespace Konclude {

	namespace Concurrent {


		/*! 
		 *
		 *		\class		CConcurrentTaskScheduler
		 *		\author		Andreas Steigmiller
		 *		\version	0.1
		 *		\brief		TODO
		 *
		 */
		class CConcurrentTaskScheduler {
			// public methods
			public:
				//! Constructor
				CConcurrentTaskScheduler();

				template <typename Functor>
				static void run(Functor functor) {
					if (QThreadPool::globalInstance()->maxThreadCount() > 1) {
						// The task is counted until it is finished, so that the process can wait
						// for it before the reasoner's data and the logger are destroyed.
						addRunningTask();
						QtConcurrent::run([functor]() mutable {
							functor();
							removeRunningTask();
						});
					} else {
						// Without a second thread in the default thread pool the task is processed
						// by the calling thread. It must not be handed over to the pool, because
						// the pool is not guaranteed to have a thread available for it and waiting
						// for a task that is never scheduled deadlocks the calling thread.
						functor();
					}
				}

				//! Waits until all tasks started with run() are finished. Other tasks of the
				//! default thread pool (for instance the placeholder tasks that block pool
				//! threads until the reasoner is closed) are not awaited.
				static void waitForRunningTasks();


			// protected methods
			protected:

			// protected variables
			protected:

			// private methods
			private:
				static void addRunningTask();
				static void removeRunningTask();

			// private variables
			private:
				static QMutex mRunningTaskMutex;
				static QWaitCondition mRunningTaskFinishedCondition;
				static qint64 mRunningTaskCount;
		};


	}; // end namespace Concurrent

}; // end namespace Konclude

#endif // KONCLUDE_CONCURRENT_CCONCURRENTTASKSCHEDULER_H
