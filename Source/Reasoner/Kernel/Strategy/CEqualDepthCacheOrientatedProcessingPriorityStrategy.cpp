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

#include "CEqualDepthCacheOrientatedProcessingPriorityStrategy.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Strategy {

				CEqualDepthCacheOrientatedProcessingPriorityStrategy::CEqualDepthCacheOrientatedProcessingPriorityStrategy() {
				}

				CEqualDepthCacheOrientatedProcessingPriorityStrategy::~CEqualDepthCacheOrientatedProcessingPriorityStrategy() {
				}

				bool CEqualDepthCacheOrientatedProcessingPriorityStrategy::isBranchedConceptContainedInCachedModel(CSatisfiableCalculationTask* branchingTask, CIndividualProcessNode* indiProcessNode, CConcept* branchedConcept, bool branchedConceptNegated) {
					bool disjunctCached = false;
					CConcreteOntology* ontology = branchingTask->getProcessingDataBox()->getOntology();
					CConsistence* consistence = ontology->getConsistence();
					if (consistence) {
						CConsistenceData* consData = consistence->getConsistenceModelData();
						if (consData) {
							CConsistenceTaskData* consTaskData = dynamic_cast<CConsistenceTaskData*>(consData);
							if (consTaskData) {
								CSatisfiableCalculationTask* compGraphCachedCalcTask = consTaskData->getCompletionGraphCachedSatisfiableTask();
								if (compGraphCachedCalcTask) {
									CIndividualProcessNodeVector* compGraphCachedProcNodeVec = compGraphCachedCalcTask->getProcessingDataBox()->getIndividualProcessNodeVector();
									if (indiProcessNode->getIndividualNodeID() <= compGraphCachedProcNodeVec->getItemMaxIndex()) {
										CIndividualProcessNode* compIndiProcNode = compGraphCachedProcNodeVec->getData(indiProcessNode->getIndividualNodeID());
										// a node that the cached graph merged into another one is represented by that node, its own label stays
										// at the state before the merge
										while (compIndiProcNode && compIndiProcNode->getMergedIntoIndividualNodeID() != compIndiProcNode->getIndividualNodeID()) {
											compIndiProcNode = compGraphCachedProcNodeVec->getData(compIndiProcNode->getMergedIntoIndividualNodeID());
										}
										if (compIndiProcNode && compIndiProcNode->getReapplyConceptLabelSet(false)->containsConcept(branchedConcept,branchedConceptNegated)) {
											disjunctCached = true;
										}
									}
								}
							}
						}
					}

					return disjunctCached;
				}


				double CEqualDepthCacheOrientatedProcessingPriorityStrategy::getPriorityForTaskBranching(CSatisfiableCalculationTask* branchingTask, CSatisfiableCalculationTask* parentTask, CConceptDescriptor* branchingConcept, bool cachedModelContainsDisjunct, cint64 branchNumber, CDisjunctBranchingStatistics* branchStats) {
					double parentDepth = parentTask->getTaskDepth();
					double priority = 0.;
					double maxBranchCount = branchingConcept->getConcept()->getOperandCount();

					// the cached model bonus (at most 0.2, as much as the learned offsets of two disjuncts can differ, so that a reliable cached
					// choice, on which other cached nodes rely, is not outranked by learned records) is weighted with how often the preferred disjunct of this disjunction led to a
					// model rather than to a clash in tasks of the same purpose (consistency, classification, realization, answering)
					double prioritySubOffset = 0.2;
					if (cachedModelContainsDisjunct) {
						double cachedModelReliability = 1.;
						CCalculationConfigurationExtension* config = branchingTask->getCalculationConfiguration();
						if (config && config->isLearnedCachedModelPreferenceReliabilityActivated()) {
							CConceptProcessData* conProData = (CConceptProcessData*)branchingConcept->getConcept()->getConceptData();
							CDisjunctionBranchingStatistics* disjunctionStats = conProData ? (CDisjunctionBranchingStatistics*)conProData->getBranchingStatistics() : nullptr;
							if (disjunctionStats) {
								cachedModelReliability = disjunctionStats->getCachedModelPreferenceReliability(branchingTask->getTaskPurpose());
							}
						}
						prioritySubOffset = 0.2 + 0.2 * cachedModelReliability;
					}

					// the learned offset (at most 0.1 in each direction) is smoothed, so that a few lucky tries do not outrank a long record,
					// and the position offset does not depend on the counters, so that the first use of a disjunct does not move it by itself
					double learningOffset = 0.0;
					double branchOffset = CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(branchNumber, (cint64)maxBranchCount);
					if (branchStats) {
						learningOffset = branchStats->getLearnedPriorityOffset();
					}

					priority = parentDepth + 1. + prioritySubOffset + learningOffset + branchOffset;
					return priority;
				}



			}; // end namespace Strategy

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
