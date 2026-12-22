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

#include "CEqualDepthTaskProcessingPriorityStrategy.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Strategy {

				CEqualDepthTaskProcessingPriorityStrategy::CEqualDepthTaskProcessingPriorityStrategy() {
				}

				CEqualDepthTaskProcessingPriorityStrategy::~CEqualDepthTaskProcessingPriorityStrategy() {
				}

				double CEqualDepthTaskProcessingPriorityStrategy::getPriorityForTaskBranching(CSatisfiableCalculationTask* branchingTask, CSatisfiableCalculationTask* parentTask, CConceptDescriptor* branchingConcept, bool cachedModelContainsDisjunct, cint64 branchNumber, CDisjunctBranchingStatistics* branchStats) {
					double parentDepth = parentTask->getTaskDepth();
					double priority = 0.;
					double maxBranchCount = branchingConcept->getConcept()->getOperandCount();
					double parentPriority = parentTask->getTaskPriority();
					//priority = parentDepth + 1. + (0.1 - branchNumber / ((1+parentDepth) * 10 * maxBranchCount));
					priority = parentDepth + 1. + (0.1 - branchNumber / (10 * maxBranchCount));
					return priority;
				}


				double CEqualDepthTaskProcessingPriorityStrategy::getPriorityForTaskQualifing(CSatisfiableCalculationTask* branchingTask, CSatisfiableCalculationTask* parentTask, bool qualifingNegated, bool cachedModelContainsQualification, CDisjunctBranchingStatistics* qualificationBranchStats) {
					double parentDepth = parentTask->getTaskDepth();
					double priority = 0.;
					double parentPriority = parentTask->getTaskPriority();
					priority = parentDepth + 1.;
					if (qualifingNegated) {
						priority += 0.1;
					}
					// the choice of the cached consistency model is known to be compatible with the other choices of that model, on which the
					// cached nodes rely, so it is tried first; only clearly different learned records of the two alternatives change that
					if (cachedModelContainsQualification) {
						priority += 0.2;
					}
					// the learned offset is in [-0.1, 0.1] for each alternative, so without a cached choice the negated qualification stays first unless the records
					// of the two alternatives clearly differ (e.g., the negated one mostly clashed and the other one mostly led to models)
					if (qualificationBranchStats) {
						priority += qualificationBranchStats->getLearnedPriorityOffset();
					}
					return priority;
				}

				double CEqualDepthTaskProcessingPriorityStrategy::getPriorityForTaskMerging(CSatisfiableCalculationTask* branchingTask, CSatisfiableCalculationTask* parentTask) {
					double parentDepth = parentTask->getTaskDepth();
					double priority = 0.;
					double parentPriority = parentTask->getTaskPriority();
					priority = parentDepth + 1.;
					return priority;
				}

				double CEqualDepthTaskProcessingPriorityStrategy::getPriorityForTaskReusing(CSatisfiableCalculationTask* branchingTask, CSatisfiableCalculationTask* parentTask, bool reusingAlternative) {
					double parentDepth = parentTask->getTaskDepth();
					double priority = 0.;
					double parentPriority = parentTask->getTaskPriority();
					priority = parentDepth + 1.;
					if (reusingAlternative) {
						priority += 0.1;
					}
					return priority;
				}

			}; // end namespace Strategy

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
