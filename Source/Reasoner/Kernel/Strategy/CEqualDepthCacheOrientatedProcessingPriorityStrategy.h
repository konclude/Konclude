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

#ifndef KONCLUDE_REASONER_KERNEL_STRATEGY_CEQUALDEPTHCACHEORIENTATEDPROCESSINGPRIORITYSTRATEGY_H
#define KONCLUDE_REASONER_KERNEL_STRATEGY_CEQUALDEPTHCACHEORIENTATEDPROCESSINGPRIORITYSTRATEGY_H

// Libraries includes


// Namespace includes
#include "CEqualDepthTaskProcessingPriorityStrategy.h"

// Other includes
#include "Reasoner/Kernel/Task/CConsistenceTaskData.h"
#include "Reasoner/Ontology/CConceptProcessData.h"
#include "Reasoner/Ontology/CDisjunctionBranchingStatistics.h"


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			using namespace Process;
			using namespace Task;

			namespace Strategy {

				/*! 
				 *
				 *		\class		CEqualDepthCacheOrientatedProcessingPriorityStrategy
				 *		\author		Andreas Steigmiller
				 *		\version	0.1
				 *		\brief		TODO
				 *
				 */
				class CEqualDepthCacheOrientatedProcessingPriorityStrategy : public CEqualDepthTaskProcessingPriorityStrategy {
					// public methods
					public:
						//! Constructor
						CEqualDepthCacheOrientatedProcessingPriorityStrategy();

						//! Destructor
						virtual ~CEqualDepthCacheOrientatedProcessingPriorityStrategy();

						virtual bool isBranchedConceptContainedInCachedModel(CSatisfiableCalculationTask* branchingTask, CIndividualProcessNode* indiProcessNode, CConcept* branchedConcept, bool branchedConceptNegated);
						virtual double getPriorityForTaskBranching(CSatisfiableCalculationTask* branchingTask, CSatisfiableCalculationTask* parentTask, CConceptDescriptor* branchingConcept, bool cachedModelContainsDisjunct, cint64 branchNumber, CDisjunctBranchingStatistics* branchStats);


					// protected methods
					protected:

					// protected variables
					protected:

					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Strategy

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_STRATEGY_CEQUALDEPTHCACHEORIENTATEDPROCESSINGPRIORITYSTRATEGY_H
