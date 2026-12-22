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

#include "CCompletionGraphCacheHandler.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Algorithm {

				CCompletionGraphCacheHandler::CCompletionGraphCacheHandler(CIndividualNodeBackendCacheHandler* backendCacheHandler) {
					mLastOntology = nullptr;
					mLastLoadedCachedCompletionGraph = false;
					mPreviousConsistencyCachedCompletionGraph = false;
					mLastConfig = nullptr;
					mBackendCacheHandler = backendCacheHandler;
					mMergedBlockableNodeIDsHashBuilt = false;
				}


				CCompletionGraphCacheHandler::~CCompletionGraphCacheHandler() {
				}


				CIndividualProcessNodeVector* CCompletionGraphCacheHandler::getDeterministicNodeVector() {
					return mDetSatProcNodeVec;
				}


				CIndividualProcessNodeVector* CCompletionGraphCacheHandler::getCompletionGraphCachedNodeVector() {
					return mCompGraphCachedProcNodeVec;
				}



				bool CCompletionGraphCacheHandler::loadConsistenceModelData(CCalculationAlgorithmContext* calcAlgContext) {
					CConcreteOntology* ontology = calcAlgContext->getProcessingDataBox()->getOntology();
					mCalcTask = calcAlgContext->getUsedSatisfiableCalculationTask();
					mIndiProcNodeVec = mCalcTask->getProcessingDataBox()->getIndividualProcessNodeVector();
					CConfiguration* config = calcAlgContext->getSatisfiableCalculationTask()->getCalculationConfiguration();
					if (mLastOntology != ontology || mLastConfig != config) {
						mLastOntology = ontology;
						mLastConfig = config;
						mIncrementalExpansionCaching = false;
						mLastLoadedCachedCompletionGraph = false;
						mPreviousConsistencyCachedCompletionGraph = false;
						mCurrentIncrementalExpansionID = 0;
						mMergedBlockableNodeIDsHashBuilt = false;
						mMergedBlockableNodeIDsHash.clear();
						CConsistence* consistence = ontology->getConsistence();
						if (consistence) {
							CConsistenceData* consData = consistence->getConsistenceModelData();
							if (consData) {
								CConsistenceTaskData* consTaskData = dynamic_cast<CConsistenceTaskData*>(consData);
								if (consTaskData) {
									mDetSatCalcTask = consTaskData->getDeterministicSatisfiableTask();
									mCompGraphCachedCalcTask = consTaskData->getCompletionGraphCachedSatisfiableTask();
									if (mDetSatCalcTask && mCompGraphCachedCalcTask) {
										mDetSatProcNodeVec = mDetSatCalcTask->getProcessingDataBox()->getIndividualProcessNodeVector();
										mCompGraphCachedProcNodeVec = mCompGraphCachedCalcTask->getProcessingDataBox()->getIndividualProcessNodeVector();
										mLastLoadedCachedCompletionGraph = true;
										mDetLocalizationTag = mDetSatCalcTask->getProcessingDataBox()->getProcessContext()->getProcessTagger()->getCurrentLocalizationTag();
									}
								}
							}
						}
						if (!mLastLoadedCachedCompletionGraph) {
							CSatisfiableTaskIncrementalConsistencyTestingAdapter* incConsTestAd = mCalcTask->getSatisfiableTaskIncrementalConsistencyTestingAdapter();
							if (incConsTestAd) {
								CConcreteOntology* prevConsOntology = incConsTestAd->getPreviousConsistentOntology();
								CConsistence* prevConsistence = prevConsOntology->getConsistence();
								if (prevConsistence) {
									CConsistenceData* prevConsData = prevConsistence->getConsistenceModelData();
									if (prevConsData) {
										CConsistenceTaskData* prevConsTaskData = dynamic_cast<CConsistenceTaskData*>(prevConsData);
										if (prevConsTaskData) {
											mDetSatCalcTask = prevConsTaskData->getDeterministicSatisfiableTask();
											mCompGraphCachedCalcTask = prevConsTaskData->getCompletionGraphCachedSatisfiableTask();
											if (mDetSatCalcTask && mCompGraphCachedCalcTask) {
												mDetSatProcNodeVec = mDetSatCalcTask->getProcessingDataBox()->getIndividualProcessNodeVector();
												mCompGraphCachedProcNodeVec = mCompGraphCachedCalcTask->getProcessingDataBox()->getIndividualProcessNodeVector();
												mPreviousConsistencyCachedCompletionGraph = true;
												mIncrementalExpansionCaching = true;
												mCurrentIncrementalExpansionID = mCalcTask->getProcessingDataBox()->getIncrementalExpansionID();
												mDetLocalizationTag = mDetSatCalcTask->getProcessingDataBox()->getProcessContext()->getProcessTagger()->getCurrentLocalizationTag();
											}
										}
									}
								}
							}
						}
					}
					return mLastLoadedCachedCompletionGraph;
				}


				bool CCompletionGraphCacheHandler::getReactivationIndividuals(CIndividualProcessNode* individualNode, CIndividualReactivationProcessingQueue* reactProcQueue, CCalculationAlgorithmContext* calcAlgContext) {
					bool addedReactivationIndi = false;
					if (loadConsistenceModelData(calcAlgContext)) {
						cint64 indiID = individualNode->getIndividualNodeID();
						CIndividualProcessNode* compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(indiID);
						CIndividualProcessNode* detCompGraphCachedIndiNode = mDetSatProcNodeVec->getData(indiID);

						if (compGraphCachedIndiNode && compGraphCachedIndiNode != detCompGraphCachedIndiNode) {
							addedReactivationIndi |= addMergeDependentReactivationIndividuals(indiID, compGraphCachedIndiNode, reactProcQueue);
							addedReactivationIndi |= addConnectedReactivationIndividuals(compGraphCachedIndiNode, reactProcQueue, calcAlgContext);

							// C13: the neighbours of a merge group of the cached graph may rely on the merge (e.g. a has-value or
							// at-most restriction that is satisfied because the cached graph merged this node into its
							// representative), so they are tested again when a member of the group loses its caching
							CIndividualProcessNode* compGraphCachedRepIndiNode = getCompletionGraphCachedRepresentativeNode(indiID);
							if (compGraphCachedRepIndiNode && compGraphCachedRepIndiNode != compGraphCachedIndiNode) {
								addedReactivationIndi |= addConnectedReactivationIndividuals(compGraphCachedRepIndiNode, reactProcQueue, calcAlgContext);
							}
						}
					}
					return addedReactivationIndi;
				}


				bool CCompletionGraphCacheHandler::addConnectedReactivationIndividuals(CIndividualProcessNode* compGraphCachedConnectedNode, CIndividualReactivationProcessingQueue* reactProcQueue, CCalculationAlgorithmContext* calcAlgContext) {
					bool addedReactivationIndi = false;
					cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
					CPROCESSINGLIST<cint64> reactivateComplGraphCachedIndiList(calcAlgContext->getTaskProcessorContext());
					CPROCESSINGSET<cint64> reactivateComplGraphCachedIndiSet(calcAlgContext->getTaskProcessorContext());

					CConnectionSuccessorSetIterator connSuccSetIt(compGraphCachedConnectedNode->getConnectionSuccessorIterator());
					while (connSuccSetIt.hasNext()) {
						cint64 connIndiID = connSuccSetIt.next();
						CIndividualProcessNode* detSatConnIndiNode = nullptr;
						if (connIndiID <= detSatIndiCount) {
							detSatConnIndiNode = mDetSatProcNodeVec->getData(connIndiID);
						}
						if (detSatConnIndiNode) {
							CIndividualProcessNode* compGraphCachedConnIndiNode = mCompGraphCachedProcNodeVec->getData(connIndiID);
							if (compGraphCachedConnIndiNode != detSatConnIndiNode) {
								addedReactivationIndi |= reactProcQueue->insertReactivationIndiviudal(detSatConnIndiNode,false);
							}
						} else {
							reactivateComplGraphCachedIndiList.append(connIndiID);
							reactivateComplGraphCachedIndiSet.insert(connIndiID);
						}
					}

					while (!reactivateComplGraphCachedIndiList.isEmpty()) {
						cint64 connIndiID = reactivateComplGraphCachedIndiList.takeFirst();
						CIndividualProcessNode* detSatConnIndiNode = nullptr;
						if (connIndiID <= detSatIndiCount) {
							detSatConnIndiNode = mDetSatProcNodeVec->getData(connIndiID);
						}
						if (!detSatConnIndiNode) {
							CIndividualProcessNode* compGraphCachedConnIndiNode = mCompGraphCachedProcNodeVec->getData(connIndiID);
							CConnectionSuccessorSetIterator connSuccSetIt(compGraphCachedConnIndiNode->getConnectionSuccessorIterator());
							while (connSuccSetIt.hasNext()) {
								cint64 connIndiID = connSuccSetIt.next();
								if (!reactivateComplGraphCachedIndiSet.contains(connIndiID)) {
									reactivateComplGraphCachedIndiSet.insert(connIndiID);
									reactivateComplGraphCachedIndiList.append(connIndiID);
								}
							}
						} else {
							addedReactivationIndi |= reactProcQueue->insertReactivationIndiviudal(detSatConnIndiNode,true);
						}
					}
					return addedReactivationIndi;
				}


				bool CCompletionGraphCacheHandler::addMergedNodesReactivation(cint64 indiID, CIndividualReactivationProcessingQueue* reactProcQueue) {
					// C11: a node that the cached graph merged into this node shares its cached state, so it has to be rebuilt as well (e.g. a
					// successor that was merged into a nominal by a non-deterministic choice and has to make its choice again). Such a node can
					// be far away from this node in the deterministic graph, e.g. if its neighbour was merged into another node by the cached
					// graph as well, hence the nodes are looked up by their merge target. Merged nominals are handled by the merging hash.
					bool addedReactivationIndi = false;
					cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
					const QVector<cint64>& mergedIndiIDs = getMergedBlockableNodeIDs(indiID);
					for (cint64 mergedIndiID : mergedIndiIDs) {
						CIndividualProcessNode* detSatMergedIndiNode = mergedIndiID <= detSatIndiCount ? mDetSatProcNodeVec->getData(mergedIndiID) : nullptr;
						if (detSatMergedIndiNode) {
							addedReactivationIndi |= reactProcQueue->insertReactivationIndiviudal(detSatMergedIndiNode, true);
						}
					}
					return addedReactivationIndi;
				}


				const QVector<cint64>& CCompletionGraphCacheHandler::getMergedBlockableNodeIDs(cint64 indiID) {
					if (!mMergedBlockableNodeIDsHashBuilt) {
						buildMergedBlockableNodeIDsHash();
					}
					QHash< cint64,QVector<cint64> >::const_iterator it = mMergedBlockableNodeIDsHash.constFind(indiID);
					if (it == mMergedBlockableNodeIDsHash.constEnd()) {
						return mNoMergedBlockableNodeIDs;
					}
					return it.value();
				}


				void CCompletionGraphCacheHandler::buildMergedBlockableNodeIDsHash() {
					// every node on the merge chain shares the cached state of the merged node (v2 into a1, a1 into a0: v2 belongs to a1 and a0)
					mMergedBlockableNodeIDsHash.clear();
					cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
					for (cint64 candIndiID = 1; candIndiID <= detSatIndiCount; ++candIndiID) {
						if (!mDetSatProcNodeVec->getData(candIndiID)) {
							continue;
						}
						CIndividualProcessNode* compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(candIndiID);
						while (compGraphCachedIndiNode && compGraphCachedIndiNode->getMergedIntoIndividualNodeID() != compGraphCachedIndiNode->getIndividualNodeID()) {
							cint64 mergedIntoIndiID = compGraphCachedIndiNode->getMergedIntoIndividualNodeID();
							mMergedBlockableNodeIDsHash[mergedIntoIndiID].append(candIndiID);
							compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(mergedIntoIndiID);
						}
					}
					mMergedBlockableNodeIDsHashBuilt = true;
				}


				bool CCompletionGraphCacheHandler::getMergeDependentReactivationIndividuals(CIndividualProcessNode* individualNode, CIndividualReactivationProcessingQueue* reactProcQueue, CCalculationAlgorithmContext* calcAlgContext) {
					if (!loadConsistenceModelData(calcAlgContext)) {
						return false;
					}
					cint64 indiID = individualNode->getIndividualNodeID();
					CIndividualProcessNode* compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(indiID);
					if (!compGraphCachedIndiNode || compGraphCachedIndiNode == mDetSatProcNodeVec->getData(indiID)) {
						return false;
					}
					bool addedReactivationIndi = addMergeDependentReactivationIndividuals(indiID, compGraphCachedIndiNode, reactProcQueue);
					addedReactivationIndi |= addPurgedSuccessorsReactivation(indiID, reactProcQueue);
					return addedReactivationIndi;
				}


				bool CCompletionGraphCacheHandler::addPurgedSuccessorsReactivation(cint64 indiID, CIndividualReactivationProcessingQueue* reactProcQueue) {
					// A successor that the deterministic graph created for the node, but that the cached graph pruned (e.g. the
					// node was merged into another node, which created its own successors), has no cached state: it is only
					// left out while the node keeps the cached state. If the node is rebuilt without a caching loss of its own
					// (forced reactivation, C11), such a successor is tested again, otherwise it would stay presumed cached with
					// unprocessed concepts (e.g. an at-most restriction that merges two nominals).
					bool addedReactivationIndi = false;
					cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
					CIndividualProcessNode* detSatIndiNode = indiID <= detSatIndiCount ? mDetSatProcNodeVec->getData(indiID) : nullptr;
					if (!detSatIndiNode) {
						return false;
					}
					CSuccessorIterator detSuccIt = detSatIndiNode->getSuccessorIterator();
					while (detSuccIt.hasNext()) {
						cint64 succIndiID = detSuccIt.nextIndividualID(true);
						CIndividualProcessNode* detSatSuccIndiNode = succIndiID <= detSatIndiCount ? mDetSatProcNodeVec->getData(succIndiID) : nullptr;
						CIndividualProcessNode* compGraphCachedSuccIndiNode = mCompGraphCachedProcNodeVec->getData(succIndiID);
						if (detSatSuccIndiNode && compGraphCachedSuccIndiNode && compGraphCachedSuccIndiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFPURGEDBLOCKED)) {
							addedReactivationIndi |= reactProcQueue->insertReactivationIndiviudal(detSatSuccIndiNode, false);
						}
					}
					return addedReactivationIndi;
				}


				bool CCompletionGraphCacheHandler::addMergeDependentReactivationIndividuals(cint64 indiID, CIndividualProcessNode* compGraphCachedIndiNode, CIndividualReactivationProcessingQueue* reactProcQueue) {
					// The cached state of a node is shared with every node that the cached graph merged with it: the node it
					// was merged into (its representative) and the nodes merged into it (blockable nodes directly or through a
					// chain, nominals through the merging hash). They are rebuilt together.
					bool addedReactivationIndi = false;
					cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
					addedReactivationIndi |= addRepresentativeNodeReactivation(indiID, reactProcQueue);
					addedReactivationIndi |= addMergedNodesReactivation(indiID, reactProcQueue);
					CIndividualMergingHash* mergingHash = compGraphCachedIndiNode->getIndividualMergingHash(false);
					if (mergingHash) {
						for (CIndividualMergingHash::const_iterator it = mergingHash->constBegin(), itEnd = mergingHash->constEnd(); it != itEnd; ++it) {
							if (it.value().isMergedWithIndividual()) {
								cint64 mergedIndiID = it.key();
								CIndividualProcessNode* compGraphCachedMergedIndiNode = mCompGraphCachedProcNodeVec->getData(-mergedIndiID);
								CIndividualProcessNode* detSatMergedIndiNode = nullptr;
								if (-mergedIndiID <= detSatIndiCount) {
									detSatMergedIndiNode = mDetSatProcNodeVec->getData(-mergedIndiID);
								}
								if (compGraphCachedMergedIndiNode != detSatMergedIndiNode && detSatMergedIndiNode) {
									addedReactivationIndi |= reactProcQueue->insertReactivationIndiviudal(detSatMergedIndiNode, true);
								}
							}
						}
					}
					return addedReactivationIndi;
				}


				bool CCompletionGraphCacheHandler::addRepresentativeNodeReactivation(cint64 indiID, CIndividualReactivationProcessingQueue* reactProcQueue) {
					CIndividualProcessNode* compGraphCachedRepIndiNode = getCompletionGraphCachedRepresentativeNode(indiID);
					if (!compGraphCachedRepIndiNode || compGraphCachedRepIndiNode->getIndividualNodeID() == indiID) {
						return false;
					}
					cint64 repIndiID = compGraphCachedRepIndiNode->getIndividualNodeID();
					CIndividualProcessNode* detSatRepIndiNode = repIndiID <= getDeterministicMaxIndividualNodeID() ? mDetSatProcNodeVec->getData(repIndiID) : nullptr;
					if (!detSatRepIndiNode) {
						return false;
					}
					return reactProcQueue->insertReactivationIndiviudal(detSatRepIndiNode, true);
				}


				cint64 CCompletionGraphCacheHandler::getDeterministicMaxIndividualNodeID() {
					// The node vector keeps the nodes with ids <= 0 (the nominal nodes) and the nodes with positive ids in
					// two halves, and getItemMaxIndex() only reports the positive half. It is -1 for a deterministic graph
					// without blockable nodes, which would exclude the nominal node with id 0.
					return qMax(mDetSatProcNodeVec->getItemMaxIndex(), (cint64)0);
				}


				CIndividualProcessNode* CCompletionGraphCacheHandler::getCompletionGraphCachedRepresentativeNode(cint64 indiID) {
					CIndividualProcessNode* compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(indiID);
					while (compGraphCachedIndiNode && compGraphCachedIndiNode->getMergedIntoIndividualNodeID() != compGraphCachedIndiNode->getIndividualNodeID()) {
						compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(compGraphCachedIndiNode->getMergedIntoIndividualNodeID());
					}
					return compGraphCachedIndiNode;
				}


				CIndividualProcessNode* CCompletionGraphCacheHandler::getCurrentRepresentativeNode(cint64 indiID) {
					CIndividualProcessNode* indiNode = mIndiProcNodeVec->getData(indiID);
					while (indiNode && indiNode->getMergedIntoIndividualNodeID() != indiNode->getIndividualNodeID()) {
						indiNode = mIndiProcNodeVec->getData(indiNode->getMergedIntoIndividualNodeID());
					}
					return indiNode;
				}


				bool CCompletionGraphCacheHandler::isCompletionGraphCachingInvalid(CIndividualProcessNode* indiNode) {
					// A node that was localized for this test without being cached is new (e.g. the constructed node)
					// or rebuilt; the same condition is used for the universal restrictions (C3).
					if (indiNode->getLocalizationTag() > mDetLocalizationTag && !indiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHED)) {
						return true;
					}
					return indiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALIDATED | CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALID);
				}


				bool CCompletionGraphCacheHandler::isIndividualNodeCompletionGraphConsistenceBlocked(CIndividualProcessNode* individualNode, bool& conceptSetExtended, CCalculationAlgorithmContext* calcAlgContext) {
					conceptSetExtended = false;
					if (loadConsistenceModelData(calcAlgContext)) {
						if (mIncrementalExpansionCaching) {
							if (individualNode->getIncrementalExpansionID() >= mCurrentIncrementalExpansionID) {
								return false;
							}
						}
						cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
						cint64 indiID = individualNode->getIndividualNodeID();
						if (indiID <= detSatIndiCount) {
							CIndividualProcessNode* detSatIndiNode = mDetSatProcNodeVec->getData(indiID);
							if (detSatIndiNode) {
								CIndividualProcessNode* compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(indiID);
								while (compGraphCachedIndiNode->getMergedIntoIndividualNodeID() != compGraphCachedIndiNode->getIndividualNodeID()) {
									compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(compGraphCachedIndiNode->getMergedIntoIndividualNodeID());
								}
								if (testCompletionGraphCached(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext)) {
									conceptSetExtended = testConceptLabelExtended(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext);
									return true;
								}
							}
						}
					}
					return false;
				}


				bool CCompletionGraphCacheHandler::isIndividualNodeCompletionGraphConsistencePresentNonBlocked(CIndividualProcessNode* individualNode, CCalculationAlgorithmContext* calcAlgContext) {
					if (loadConsistenceModelData(calcAlgContext)) {
						if (mIncrementalExpansionCaching) {
							if (individualNode->getIncrementalExpansionID() >= mCurrentIncrementalExpansionID) {
								return false;
							}
						}
						// getItemMaxIndex() only reports the positive half of the node vector (see getDeterministicMaxIndividualNodeID())
						cint64 nonDetSatIndiCount = qMax(mCompGraphCachedProcNodeVec->getItemMaxIndex(), (cint64)0);
						cint64 indiID = individualNode->getIndividualNodeID();
						if (indiID <= nonDetSatIndiCount) {
							CIndividualProcessNode* compGraphCachedIndiNode = mCompGraphCachedProcNodeVec->getData(indiID);
							if (compGraphCachedIndiNode) {
								bool blocked = compGraphCachedIndiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFDIRECTBLOCKED | CIndividualProcessNode::PRFINDIRECTBLOCKED | CIndividualProcessNode::PRFPROCESSINGBLOCKED);
								return !blocked;
							}							
						}
					}
					return false;
				}



				bool CCompletionGraphCacheHandler::testConceptLabelExtended(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {
					CReapplyConceptLabelSet* conSet = individualNode->getReapplyConceptLabelSet(false);
					CReapplyConceptLabelSet* detCachedConSet = detSatIndiNode->getReapplyConceptLabelSet(false);
					if (conSet->getAddingSortedConceptDescriptionLinker() != detCachedConSet->getAddingSortedConceptDescriptionLinker()) {
						return true;
					}
					return false;
				}



				bool CCompletionGraphCacheHandler::testCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {
					// A node that the cached graph pruned (e.g. a successor of a node that was merged into another node)
					// is not part of the cached model, its state is no witness for the current node.
					if (compGraphCachedIndiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFPURGEDBLOCKED)) {
						return false;
					}
					bool cached = true;
					if (cached) {
						cached &= testConceptLabelSubSetCompletionGraphCached(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext);
					}
					if (cached) {
						cached &= testDistinctSubSetCompletionGraphCached(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext);
					}
					if (cached) {
						cached &= testMergingSubSetCompletionGraphCached(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext);
					}
					if (cached) {
						cached &= testBindingSubSetCompletionGraphCached(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext);
					}
					if (cached) {
						cached &= testNeighbourSubSetCompletionGraphCached(individualNode,detSatIndiNode,compGraphCachedIndiNode,calcAlgContext);
					}
					return cached;
				}



				bool CCompletionGraphCacheHandler::testNeighbourSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {
					// C8: a neighbour of the node in the cached graph that is no longer cached has to be a neighbour in
					// the current graph as well. Otherwise the cached expansion of the node depends on a link, e.g. one
					// moved by a non-deterministic merge, that the rebuilt neighbour does not have, and the cardinality
					// restrictions of the node and of the neighbour are no longer checked against it. Only links that
					// the cached graph added non-deterministically can be missing.
					CReapplyRoleSuccessorHash* cachedSuccHash = compGraphCachedIndiNode->getReapplyRoleSuccessorHash(false);
					if (!cachedSuccHash || cachedSuccHash == detSatIndiNode->getReapplyRoleSuccessorHash(false)) {
						return true;
					}
					cint64 indiID = individualNode->getIndividualNodeID();
					CSuccessorIterator cachedSuccIt = compGraphCachedIndiNode->getSuccessorIterator();
					while (cachedSuccIt.hasNext()) {
						cint64 cachedNeighbourIndiID = cachedSuccIt.nextIndividualID(true);
						CIndividualProcessNode* neighbourIndiNode = getCurrentRepresentativeNode(cachedNeighbourIndiID);
						if (neighbourIndiNode && neighbourIndiNode->getIndividualNodeID() != indiID && isCompletionGraphCachingInvalid(neighbourIndiNode)) {
							// a node that is not processed again still refers to a neighbour that was merged in the
							// current graph by the neighbour's own id, so both ids count as connected
							if (!individualNode->hasSuccessorIndividualNode(cachedNeighbourIndiID) && !individualNode->hasSuccessorIndividualNode(neighbourIndiNode->getIndividualNodeID())) {
								return false;
							}
						}
					}
					return true;
				}



				bool CCompletionGraphCacheHandler::testMergingSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {
					return true;
				}


				bool CCompletionGraphCacheHandler::testDistinctSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {
					CDistinctHash* subDistinctHash = individualNode->getDistinctHash(false);
					CDistinctHash* superDistinctHash = compGraphCachedIndiNode->getDistinctHash(false);
					if (subDistinctHash) {
						if (!superDistinctHash) {
							return false;
						}
						for (CDistinctHash::const_iterator it = subDistinctHash->constBegin(), itEnd = subDistinctHash->constEnd(); it != itEnd; ++it) {
							cint64 disIndiID = it.key();
							if (!superDistinctHash->isIndividualDistinct(disIndiID)) {
								return false;
							}
						}
					}
					return true;
				}



				bool CCompletionGraphCacheHandler::testBindingSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {

					CConceptRepresentativePropagationSetHash* compGraphCachedVarRepBindSetHash = compGraphCachedIndiNode->getConceptRepresentativePropagationSetHash(false);
					CConceptPropagationBindingSetHash* compGraphCachedPropBindSetHash = compGraphCachedIndiNode->getConceptPropagationBindingSetHash(false);
					CConceptVariableBindingPathSetHash* compGraphCachedVarBindSetHash = compGraphCachedIndiNode->getConceptVariableBindingPathSetHash(false);


					CConceptRepresentativePropagationSetHash* indiVarRepBindSetHash = individualNode->getConceptRepresentativePropagationSetHash(false);
					CConceptPropagationBindingSetHash* indiPropBindSetHash = individualNode->getConceptPropagationBindingSetHash(false);
					CConceptVariableBindingPathSetHash* indiVarBindSetHash = individualNode->getConceptVariableBindingPathSetHash(false);

					if (indiVarRepBindSetHash || indiPropBindSetHash || indiVarRepBindSetHash) {
						CReapplyConceptLabelSet* subConceptSet = individualNode->getReapplyConceptLabelSet(false);
						CReapplyConceptLabelSetIterator subConSetIt = subConceptSet->getConceptLabelSetIterator(true, false, false);
						while (subConSetIt.hasValue()) {
							CConceptDescriptor* subConDes = subConSetIt.getConceptDescriptor();
							CConcept* concept = subConDes->getConcept();

							CConceptOperator* conOperator = concept->getConceptOperator();
							if (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCFS_PROPAGATION_BIND_TYPE)) {
								if (indiPropBindSetHash) {
									CPropagationBindingSet* indiPropBindSet = indiPropBindSetHash->getPropagationBindingSet(concept, false);
									if (indiPropBindSet) {
										CPropagationBindingMap* indiPropBindMap = indiPropBindSet->getPropagationBindingMap();
										if (!indiPropBindMap->empty()) {
											if (!compGraphCachedPropBindSetHash) {
												return false;
											}
											CPropagationBindingSet* compGraphCachedPropBindSet = compGraphCachedPropBindSetHash->getPropagationBindingSet(concept, false);
											if (!compGraphCachedPropBindSet) {
												return false;
											}
											CPropagationBindingMap* compGraphCachedPropBindMap = compGraphCachedPropBindSet->getPropagationBindingMap();

											if (!indiPropBindMap->isKeySubSetOf(compGraphCachedPropBindMap)) {
												return false;
											}
										}
									}
								}
							}
							if (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCFS_VARIABLE_BIND_TYPE)) {
								if (indiVarBindSetHash) {
									CVariableBindingPathSet* indiVarBindSet = indiVarBindSetHash->getVariableBindingPathSet(concept, false);
									if (indiVarBindSet) {
										CVariableBindingPathMap* indiVarBindMap = indiVarBindSet->getVariableBindingPathMap();
										if (!indiVarBindMap->empty()) {
											if (!compGraphCachedVarBindSetHash) {
												return false;
											}
											CVariableBindingPathSet* compGraphCachedVarBindSet = compGraphCachedVarBindSetHash->getVariableBindingPathSet(concept, false);
											if (!compGraphCachedVarBindSet) {
												return false;
											}
											CVariableBindingPathMap* compGraphCachedVarBindMap = compGraphCachedVarBindSet->getVariableBindingPathMap();

											if (!indiVarBindMap->isKeySubSetOf(compGraphCachedVarBindMap)) {
												return false;
											}
										}
									}
								}
								if (indiVarRepBindSetHash) {
									CRepresentativePropagationSet* indiVarRepBindSet = indiVarRepBindSetHash->getRepresentativePropagationSet(concept, false);
									if (indiVarRepBindSet) {
										CRepresentativePropagationMap* indiVarRepBindMap = indiVarRepBindSet->getRepresentativePropagationMap();
										if (!indiVarRepBindMap->empty()) {
											if (!compGraphCachedVarRepBindSetHash) {
												return false;
											}
											CRepresentativePropagationSet* compGraphCachedVarRepBindSet = compGraphCachedVarRepBindSetHash->getRepresentativePropagationSet(concept, false);
											if (!compGraphCachedVarRepBindSet) {
												return false;
											}
											CRepresentativePropagationMap* compGraphCachedVarRepBindMap = compGraphCachedVarRepBindSet->getRepresentativePropagationMap();

											if (!indiVarRepBindMap->isKeySubSetOf(compGraphCachedVarRepBindMap)) {
												return false;
											}
										}
									}
								}
							}

							subConSetIt.moveNext();
						}
					}
					return true;
				}


				bool CCompletionGraphCacheHandler::testConceptLabelSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext) {
					CReapplyConceptLabelSet* subConceptSet = individualNode->getReapplyConceptLabelSet(false);
					CReapplyConceptLabelSet* superConceptSet = compGraphCachedIndiNode->getReapplyConceptLabelSet(false);
					cint64 subConSetCount = subConceptSet->getConceptCount();
					cint64 superConSetCount = superConceptSet->getConceptCount();
					if (subConSetCount > superConSetCount) {
						return false;
					}
					if (superConSetCount == 0) {
						return true;
					}
					CReapplyConceptLabelSetIterator subConSetIt = subConceptSet->getConceptLabelSetIterator(true,false,false);
					CReapplyConceptLabelSetIterator superConSetIt = superConceptSet->getConceptLabelSetIterator(true,false,false);
					CConceptDescriptor* superConDes = superConSetIt.getConceptDescriptor();
					cint64 superConTag = superConDes->getConceptTag();
					superConSetIt.moveNext();
					bool contained = false;
					while (subConSetIt.hasValue()) {
						CConceptDescriptor* subConDes = subConSetIt.getConceptDescriptor();
						cint64 subConTag = subConDes->getConceptTag();

						while (superConTag < subConTag) {
							if (!superConSetIt.hasValue()) {
								return false;
							}
							if (testCriticalConcept(individualNode,detSatIndiNode,compGraphCachedIndiNode,superConDes,contained,calcAlgContext)) {
								return false;
							}
							contained = false;
							superConDes = superConSetIt.getConceptDescriptor();
							superConTag = superConDes->getConceptTag();
							superConSetIt.moveNext();
						}
						if (subConTag != superConTag) {
							return false;
						} else {
							if (subConDes->isNegated() != superConDes->isNegated()) {
								return false;
							}
							contained = true;
						}
						subConSetIt.moveNext();
					}

					while (superConSetIt.hasValue()) {
						if (testCriticalConcept(individualNode,detSatIndiNode,compGraphCachedIndiNode,superConDes,contained,calcAlgContext)) {
							return false;
						}
						contained = false;
						superConDes = superConSetIt.getConceptDescriptor();
						superConTag = superConDes->getConceptTag();
						superConSetIt.moveNext();
					}
					if (testCriticalConcept(individualNode,detSatIndiNode,compGraphCachedIndiNode,superConDes,contained,calcAlgContext)) {
						return false;
					}

					return true;
				}


				bool CCompletionGraphCacheHandler::testCriticalConcept(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CConceptDescriptor* conDes, bool containedFlag, CCalculationAlgorithmContext* calcAlgContext) {
					CConcept* concept = conDes->getConcept();
					bool conNegation = conDes->getNegation();
					cint64 opCode = concept->getOperatorCode();
					CRole* role = concept->getRole();
					CConceptOperator* conOperator = concept->getConceptOperator();
					if (!containedFlag) {
						if (!conNegation && (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCFS_ALL_AQALL_TYPE)) || conNegation && opCode == CCSOME || !conNegation && (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCFS_AQAND_TYPE))) {
							return testCriticalB2AutomateTransitionOperands(individualNode,detSatIndiNode,compGraphCachedIndiNode,concept, conNegation,calcAlgContext);
						}
					}
					if (!conNegation && (opCode == CCSOME || opCode == CCVALUE || opCode == CCATLEAST) || conNegation && (opCode == CCALL || opCode == CCATMOST)) {
						if (testCriticalExistentialWitnesses(individualNode, compGraphCachedIndiNode, concept, conNegation, calcAlgContext)) {
							return true;
						}
					}
					if (!conNegation && opCode == CCATMOST || conNegation && opCode == CCATLEAST) {
						if (testCriticalAtMostMergeGroups(compGraphCachedIndiNode, concept, conNegation)) {
							return true;
						}
					}
					if (!conNegation && opCode == CCATMOST || conNegation && opCode == CCATLEAST) {
						// check cardinality
						cint64 cardinality = concept->getParameter() - 1*conNegation;

						bool nominalIndiNode = individualNode->isNominalIndividualNode();

						cint64 updatedCardinality = 0;
						CRoleSuccessorLinkIterator succLinkIt = individualNode->getRoleSuccessorLinkIterator(role);
						while (updatedCardinality <= cardinality && succLinkIt.hasNext()) {
							CIndividualLinkEdge* link = succLinkIt.next();
							CSortedNegLinker<CConcept*>* opConLinkerIt = concept->getOperandList();
							CIndividualProcessNode* succIndi = link->getOppositeIndividual(individualNode);
							if (link->isLocalizationTagUpdated(calcAlgContext->getUsedProcessTagger())) {
								succIndi = mIndiProcNodeVec->getData(link->getOppositeIndividualID(individualNode));
							}
							if (nominalIndiNode) {
								if (link->getCreatorIndividualID() != individualNode->getIndividualNodeID()) {
									if (succIndi->isBlockableIndividual()) {
										// requires NN-rule
										return true;
									}
								}
							}
							if (succIndi->getLocalizationTag() > mDetLocalizationTag) {
								// C4 counts the neighbours that are new (e.g. the test node) or rebuilt in this test and whose
								// label does not exclude the qualification C, i.e. does not contain nnf(not C)
								if (!succIndi->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHED) || succIndi->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALIDATED | CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALID)) {
									bool containsSomeOps = true;
									if (opConLinkerIt) {
										containsSomeOps = false;
										while (opConLinkerIt && !containsSomeOps) {
											// not (>= n r.C) is (<= n-1 r.C), so the qualification keeps its polarity
											bool opNegated = opConLinkerIt->isNegated();
											CConcept* opCon = opConLinkerIt->getData();
											bool containsNegated = false;
											CReapplyConceptLabelSet* succConSet = succIndi->getReapplyConceptLabelSet(false);
											if (succConSet) {
												if (succConSet->containsConcept(opCon, &containsNegated)) {
													if (containsNegated == opNegated) {
														containsSomeOps = true;
													}
												} else {
													containsSomeOps = true;
												}
											}
											opConLinkerIt = opConLinkerIt->getNext();
										}
									}
									if (containsSomeOps) {
										// a neighbour that is also an r-neighbour in the cached graph is counted with the cached
										// neighbours below; any other one, e.g. an individual whose link was only expanded from the
										// backend cache in this test, is counted here
										// (only if the cached graph counts it there, i.e. its cached label has the qualification: a
										// neighbour that excluded the qualification in the cached graph, e.g. by the choice not C, and
										// has it again after it was rebuilt, is counted here)
										CIndividualProcessNode* corrCachedSuccIndi = mCompGraphCachedProcNodeVec->getData(succIndi->getIndividualNodeID());
										if (!corrCachedSuccIndi || corrCachedSuccIndi->getMergedIntoIndividualNodeID() != succIndi->getIndividualNodeID() || corrCachedSuccIndi->getLastMergedIntoIndividualNode() != succIndi->getLastMergedIntoIndividualNode()
												|| !compGraphCachedIndiNode->hasRoleSuccessorToIndividual(role, corrCachedSuccIndi, false) || !hasCachedQualification(corrCachedSuccIndi, concept)) {
											++updatedCardinality;
										}
									}
								}
							}
						}

						if (updatedCardinality > cardinality) {
							return true;
						}



						CReapplyRoleSuccessorHash* cachedSuccHash = compGraphCachedIndiNode->getReapplyRoleSuccessorHash(false);
						if (cachedSuccHash) {
							cint64 linkCount = 0;
							CRoleSuccessorLinkIterator succLinkIt = cachedSuccHash->getRoleSuccessorLinkIterator(role, &linkCount);

							// check whether some links are lazily expanded from backend cache
							if (individualNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFSYNCHRONIZEDBACKENNEIGHBOURDPARTIALEXPANSION)) {

								visitMergedIndividualsBackendSynchronisationData(individualNode, [&](CIndividualProcessNode* baseIndiNode, CIndividualProcessNode* mergedDataIndiNode) -> bool {
									CIndividualNodeRepresentativeMemoryBackendCacheSynchronisationData* mergedBackendSyncData = (CIndividualNodeRepresentativeMemoryBackendCacheSynchronisationData*)mergedDataIndiNode->getIndividualBackendCacheSynchronisationData(false);
									if (mergedBackendSyncData) {
										CBackendRepresentativeMemoryCacheIndividualAssociationData* mergedAssocData = mergedBackendSyncData->getAssocitaionData();
										mBackendCacheHandler->visitNeighbourIndividualIdsForRole(mergedAssocData, role, [&](cint64 neighbourIndividualId, CBackendRepresentativeMemoryLabelCacheItem* neighbourRoleSetLabel, bool nondeterministic)->bool {

											CIndividualProcessNode* neighbourIndiNode = mIndiProcNodeVec->getData(-neighbourIndividualId);
											while (neighbourIndiNode->getMergedIntoIndividualNodeID() != neighbourIndiNode->getIndividualNodeID()) {
												neighbourIndiNode = mIndiProcNodeVec->getData(neighbourIndiNode->getMergedIntoIndividualNodeID());
											}

											if (!neighbourIndiNode || neighbourIndiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALIDATED | CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALID)) {

												CIndividualProcessNode* neighbourCompCachedIndiNode = mCompGraphCachedProcNodeVec->getData(-neighbourIndividualId);
												while (neighbourCompCachedIndiNode && neighbourCompCachedIndiNode->getMergedIntoIndividualNodeID() != neighbourCompCachedIndiNode->getIndividualNodeID()) {
													neighbourCompCachedIndiNode = mCompGraphCachedProcNodeVec->getData(neighbourCompCachedIndiNode->getMergedIntoIndividualNodeID());
												}

												if (neighbourCompCachedIndiNode && compGraphCachedIndiNode->hasRoleSuccessorToIndividual(role, neighbourCompCachedIndiNode, false)) {

													bool containsSomeOps = true;
													CSortedNegLinker<CConcept*>* opConLinkerIt = concept->getOperandList();
													if (opConLinkerIt) {
														containsSomeOps = false;
														while (opConLinkerIt && !containsSomeOps) {
															bool opNegated = opConLinkerIt->isNegated();
															CConcept* opCon = opConLinkerIt->getData();
															CReapplyConceptLabelSet* succConSet = neighbourCompCachedIndiNode->getReapplyConceptLabelSet(false);
															if (succConSet && succConSet->containsConcept(opCon, opNegated)) {
																containsSomeOps = true;
															}
															opConLinkerIt = opConLinkerIt->getNext();
														}
													}
													if (containsSomeOps && !neighbourIndiNode || !individualNode->hasRoleSuccessorToIndividual(role, neighbourIndiNode, false)) {
														++updatedCardinality;
													}

												}
											}

											return updatedCardinality <= cardinality;
										}, true, calcAlgContext);
									}

									return updatedCardinality <= cardinality;
								}, calcAlgContext);


								if (updatedCardinality > cardinality) {
									return true;
								}
							}

							if (cardinality - linkCount < updatedCardinality) {

								cint64 cachedCardinality = 0;
								while (succLinkIt.hasNext()) {
									CIndividualLinkEdge* link = succLinkIt.next();
									CSortedNegLinker<CConcept*>* opConLinkerIt = concept->getOperandList();
									if (!opConLinkerIt) {
										++cachedCardinality;
									} else {
										CIndividualProcessNode* succIndi = link->getOppositeIndividual(individualNode);
										if (link->isLocalizationTagUpdated(mCompGraphCachedCalcTask->getProcessingDataBox()->getProcessContext()->getUsedProcessTagger())) {
											succIndi = mCompGraphCachedProcNodeVec->getData(link->getOppositeIndividualID(individualNode));
										}
										bool containsSomeOps = false;
										while (opConLinkerIt && !containsSomeOps) {
											bool opNegated = opConLinkerIt->isNegated();
											CConcept* opCon = opConLinkerIt->getData();
											CReapplyConceptLabelSet* succConSet = succIndi->getReapplyConceptLabelSet(false);
											if (succConSet && succConSet->containsConcept(opCon,opNegated)) {
												containsSomeOps = true;
											}
											opConLinkerIt = opConLinkerIt->getNext();
										}
										if (containsSomeOps) {
											++cachedCardinality;
										}
									}
									if (updatedCardinality + cachedCardinality > cardinality) {
										return true;
									}
								}

							}
						}

					}
					return false;
				}







				bool CCompletionGraphCacheHandler::testCriticalExistentialWitnesses(CIndividualProcessNode* individualNode, CIndividualProcessNode* compGraphCachedIndiNode, CConcept* concept, bool conNegation, CCalculationAlgorithmContext* calcAlgContext) {
					// C13: an existential restriction (some, has-value, at-least) of the cached node is satisfied in the
					// cached graph by its witnesses, i.e. its neighbours over the role with the qualification. The node may
					// keep its cached state only while enough of these witnesses still hold in the current graph. A witness
					// no longer holds if it is rebuilt in this test without the qualification or the link, or if a merge of
					// the cached graph that it belongs to is not repeated, e.g. a nominal that the cached graph merged into
					// the witness by a choice of the node is rebuilt on its own.
					cint64 requiredCount = 1;
					cint64 opCode = concept->getOperatorCode();
					if (!conNegation && opCode == CCATLEAST) {
						requiredCount = concept->getParameter();
					} else if (conNegation && opCode == CCATMOST) {
						requiredCount = concept->getParameter() + 1;
					}
					if (requiredCount <= 0) {
						return false;
					}
					CReapplyRoleSuccessorHash* cachedSuccHash = compGraphCachedIndiNode->getReapplyRoleSuccessorHash(false);
					if (!cachedSuccHash) {
						return false;
					}
					CRole* role = concept->getRole();
					cint64 linkCount = 0;
					CRoleSuccessorLinkIterator succLinkIt = cachedSuccHash->getRoleSuccessorLinkIterator(role, &linkCount);
					cint64 compGraphCachedIndiID = compGraphCachedIndiNode->getIndividualNodeID();
					cint64 supportedCount = 0;
					bool unsupportedWitness = false;
					while (succLinkIt.hasNext()) {
						CIndividualLinkEdge* link = succLinkIt.next();
						CIndividualProcessNode* witnessNode = getCompletionGraphCachedRepresentativeNode(link->getOppositeIndividualID(compGraphCachedIndiID));
						if (!witnessNode || !hasWitnessQualification(witnessNode, concept, conNegation)) {
							continue;
						}
						if (isExistentialWitnessSupported(individualNode, witnessNode, concept, conNegation, calcAlgContext)) {
							if (++supportedCount >= requiredCount) {
								return false;
							}
						} else {
							unsupportedWitness = true;
						}
					}
					// without a lost witness, the restriction is satisfied as in the cached graph (e.g. by the backend cache)
					return unsupportedWitness;
				}


				bool CCompletionGraphCacheHandler::hasWitnessQualification(CIndividualProcessNode* witnessNode, CConcept* concept, bool conNegation) {
					cint64 opCode = concept->getOperatorCode();
					if (opCode == CCVALUE) {
						CIndividual* indi = concept->getNominalIndividual();
						if (!indi) {
							return false;
						}
						CIndividualProcessNode* nominalRepNode = getCompletionGraphCachedRepresentativeNode(-indi->getIndividualID());
						return nominalRepNode == witnessNode;
					}
					// the operand of a negated universal restriction is negated, the qualification of a negated at-most
					// restriction keeps its polarity
					bool flipNegation = conNegation && opCode == CCALL;
					CReapplyConceptLabelSet* conSet = witnessNode->getReapplyConceptLabelSet(false);
					for (CSortedNegLinker<CConcept*>* opConLinkerIt = concept->getOperandList(); opConLinkerIt; opConLinkerIt = opConLinkerIt->getNext()) {
						if (!conSet || !conSet->containsConcept(opConLinkerIt->getData(), opConLinkerIt->isNegated() ^ flipNegation)) {
							return false;
						}
					}
					return true;
				}


				bool CCompletionGraphCacheHandler::hasCachedQualification(CIndividualProcessNode* compGraphCachedNode, CConcept* concept) {
					// whether C4 counts the node as a cached neighbour of an at-most restriction, i.e. its cached label contains some
					// operand of the qualification (with the same polarity), as in the count of the cached neighbours
					CSortedNegLinker<CConcept*>* opConLinkerIt = concept->getOperandList();
					if (!opConLinkerIt) {
						return true;
					}
					CReapplyConceptLabelSet* conSet = compGraphCachedNode->getReapplyConceptLabelSet(false);
					for (; opConLinkerIt; opConLinkerIt = opConLinkerIt->getNext()) {
						if (conSet && conSet->containsConcept(opConLinkerIt->getData(), opConLinkerIt->isNegated())) {
							return true;
						}
					}
					return false;
				}


				bool CCompletionGraphCacheHandler::isExistentialWitnessSupported(CIndividualProcessNode* individualNode, CIndividualProcessNode* witnessCompGraphCachedNode, CConcept* concept, bool conNegation, CCalculationAlgorithmContext* calcAlgContext) {
					cint64 witnessID = witnessCompGraphCachedNode->getIndividualNodeID();
					if (witnessID > getDeterministicMaxIndividualNodeID() || !mDetSatProcNodeVec->getData(witnessID)) {
						// a node that only the cached graph has, e.g. a successor that the node created itself, belongs to
						// the cached state of the node
						return true;
					}
					if (isCompletionGraphCachedMergeGroupIntact(witnessCompGraphCachedNode) && isCurrentNodeCompletionGraphCacheValid(witnessID)) {
						return true;
					}
					// the witness is rebuilt or its merge group is broken: it has to be a witness in the current graph (the
					// links between individuals are not checked, they may only be available from the backend cache, a link
					// that the cached graph added to a rebuilt neighbour is covered by the neighbour test C8)
					CIndividualProcessNode* currentWitnessNode = getCurrentRepresentativeNode(witnessID);
					if (!currentWitnessNode) {
						return false;
					}
					if (concept->getOperatorCode() == CCVALUE) {
						// the nominal has to be represented by the witness or be a neighbour of the node in the current graph
						CIndividualProcessNode* currentNominalNode = getCurrentRepresentativeNode(-concept->getNominalIndividual()->getIndividualID());
						if (!currentNominalNode) {
							return false;
						}
						return currentNominalNode == currentWitnessNode || individualNode->hasRoleSuccessorToIndividual(concept->getRole(), currentNominalNode, false);
					}
					return hasWitnessQualification(currentWitnessNode, concept, conNegation);
				}


				bool CCompletionGraphCacheHandler::testCriticalAtMostMergeGroups(CIndividualProcessNode* compGraphCachedIndiNode, CConcept* concept, bool conNegation) {
					// C13: the cached graph may satisfy an at-most restriction of the node by merging neighbours. If such a
					// merge is not repeated in the current graph, the members of the merge group are separate neighbours
					// again and are counted one by one.
					CReapplyRoleSuccessorHash* cachedSuccHash = compGraphCachedIndiNode->getReapplyRoleSuccessorHash(false);
					if (!cachedSuccHash) {
						return false;
					}
					cint64 cardinality = concept->getParameter() - 1 * conNegation;
					cint64 linkCount = 0;
					CRoleSuccessorLinkIterator succLinkIt = cachedSuccHash->getRoleSuccessorLinkIterator(concept->getRole(), &linkCount);
					cint64 compGraphCachedIndiID = compGraphCachedIndiNode->getIndividualNodeID();
					cint64 count = 0;
					bool brokenGroup = false;
					QSet<CIndividualProcessNode*> countedCurrentNodes;
					while (succLinkIt.hasNext()) {
						CIndividualLinkEdge* link = succLinkIt.next();
						CIndividualProcessNode* neighbourNode = getCompletionGraphCachedRepresentativeNode(link->getOppositeIndividualID(compGraphCachedIndiID));
						if (!neighbourNode || !hasWitnessQualification(neighbourNode, concept, false)) {
							continue;
						}
						if (isCompletionGraphCachedMergeGroupIntact(neighbourNode)) {
							++count;
						} else {
							brokenGroup = true;
							countedCurrentNodes.clear();
							visitCompletionGraphCachedMergeGroupMembers(neighbourNode, [&](cint64 memberID) {
								countedCurrentNodes.insert(getCurrentRepresentativeNode(memberID));
							});
							count += countedCurrentNodes.size();
						}
					}
					return brokenGroup && count > cardinality;
				}


				void CCompletionGraphCacheHandler::visitCompletionGraphCachedMergeGroupMembers(CIndividualProcessNode* compGraphCachedRepNode, function<void(cint64 memberID)> visitFunc) {
					// the members of a merge group of the cached graph that the deterministic graph has: the representative,
					// the blockable nodes merged into it (directly or through a chain) and the merged nominals
					cint64 repID = compGraphCachedRepNode->getIndividualNodeID();
					cint64 detSatIndiCount = getDeterministicMaxIndividualNodeID();
					auto visitMember = [&](cint64 memberID) {
						if (memberID <= detSatIndiCount && mDetSatProcNodeVec->getData(memberID)) {
							visitFunc(memberID);
						}
					};
					visitMember(repID);
					for (cint64 mergedIndiID : getMergedBlockableNodeIDs(repID)) {
						visitMember(mergedIndiID);
					}
					CIndividualMergingHash* mergingHash = compGraphCachedRepNode->getIndividualMergingHash(false);
					if (mergingHash) {
						for (CIndividualMergingHash::const_iterator it = mergingHash->constBegin(), itEnd = mergingHash->constEnd(); it != itEnd; ++it) {
							cint64 mergedNodeID = -it.key();
							if (it.value().isMergedWithIndividual() && mergedNodeID != repID) {
								visitMember(mergedNodeID);
							}
						}
					}
				}


				bool CCompletionGraphCacheHandler::isCompletionGraphCachedMergeGroupIntact(CIndividualProcessNode* compGraphCachedRepNode) {
					// The cached graph merged the members of the group into one node. The merge still holds if every member
					// keeps its cached state (it is represented by the cached graph) or if the current graph merged all
					// members into one node as well; a group with rebuilt and cached members, or with members in different
					// current nodes, is broken.
					cint64 memberCount = 0;
					bool allCacheValid = true;
					bool allMergedTogether = true;
					CIndividualProcessNode* commonRepNode = getCurrentRepresentativeNode(compGraphCachedRepNode->getIndividualNodeID());
					visitCompletionGraphCachedMergeGroupMembers(compGraphCachedRepNode, [&](cint64 memberID) {
						++memberCount;
						if (!isCurrentNodeCompletionGraphCacheValid(memberID)) {
							allCacheValid = false;
						}
						if (getCurrentRepresentativeNode(memberID) != commonRepNode) {
							allMergedTogether = false;
						}
					});
					return memberCount <= 1 || allCacheValid || allMergedTogether;
				}


				bool CCompletionGraphCacheHandler::isCurrentNodeCompletionGraphCacheValid(cint64 indiID) {
					CIndividualProcessNode* indiNode = mIndiProcNodeVec->getData(indiID);
					if (!indiNode) {
						return true;
					}
					if (indiNode->getMergedIntoIndividualNodeID() != indiNode->getIndividualNodeID()) {
						return false;
					}
					return !isCompletionGraphCachingInvalid(indiNode);
				}


				bool CCompletionGraphCacheHandler::visitMergedIndividualsBackendSynchronisationData(CIndividualProcessNode* indiNode, function<bool(CIndividualProcessNode* baseIndiNode, CIndividualProcessNode* mergedDataIndiNode)> visitFunc, CCalculationAlgorithmContext* calcAlgContext) {
					bool visited = false;
					bool continueVisiting = true;
					CIndividualNodeRepresentativeMemoryBackendCacheSynchronisationData* backendSyncData = (CIndividualNodeRepresentativeMemoryBackendCacheSynchronisationData*)indiNode->getIndividualBackendCacheSynchronisationData(false);
					if (backendSyncData) {
						continueVisiting = visitFunc(indiNode, indiNode);
						visited = true;
					}
					// the node itself may have no backend data (e.g., a new nominal or without loading individuals from the backend cache),
					// then every merged individual with backend data is visited
					CBackendRepresentativeMemoryCacheIndividualAssociationData* assocData = backendSyncData ? backendSyncData->getAssocitaionData() : nullptr;
					CBackendRepresentativeMemoryLabelCacheItem* detSameIndiLabel = assocData ? assocData->getLabelCacheEntry(CBackendRepresentativeMemoryLabelCacheItem::DETERMINISTIC_SAME_INDIVIDUAL_SET_LABEL) : nullptr;
					CIndividualMergingHash* mergingHash = indiNode->getIndividualMergingHash(false);
					if (mergingHash) {
						for (CXLinker<cint64>* newIndiMergedLinkerIt = mergingHash->getMergedIndividualLinker(); newIndiMergedLinkerIt && continueVisiting; newIndiMergedLinkerIt = newIndiMergedLinkerIt->getNext()) {
							cint64 newIndiMergedId = newIndiMergedLinkerIt->getData();

							if (!assocData || !mBackendCacheHandler->hasIndividualIdsInAssociatedIndividualSetLabel(assocData, detSameIndiLabel, newIndiMergedId)) {

								CIndividualProcessNode* backendSyncDataIndiNode = mIndiProcNodeVec->getData(-newIndiMergedId);

								if (backendSyncDataIndiNode && backendSyncDataIndiNode->getIndividualBackendCacheSynchronisationData(false)) {
									continueVisiting = visitFunc(indiNode, backendSyncDataIndiNode);
									visited = true;
								}
							}
						}
					}
					return visited;
				}




				bool CCompletionGraphCacheHandler::testCriticalB2AutomateTransitionOperands(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CConcept* concept, bool conNegation, CCalculationAlgorithmContext* calcAlgContext) {
					cint64 opCode = concept->getOperatorCode();
					CConceptOperator* conOperator = concept->getConceptOperator();
					if (!conNegation && conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCFS_AQAND_TYPE)) {
						// recursive
						CSortedNegLinker<CConcept*>* opLinkerIt = concept->getOperandList();
						while (opLinkerIt) {
							CConcept* opConcept = opLinkerIt->getData();
							if (testCriticalB2AutomateTransitionOperands(individualNode,detSatIndiNode,compGraphCachedIndiNode,opConcept, opLinkerIt->isNegated() ^ conNegation,calcAlgContext)) {
								return true;
							}
							opLinkerIt = opLinkerIt->getNext();
						}
					} else if (!conNegation && (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCFS_ALL_AQALL_TYPE)) || conNegation && opCode == CCSOME) {
						CRole* conRole = concept->getRole();
						CRoleSuccessorLinkIterator succLinkIt = individualNode->getRoleSuccessorLinkIterator(conRole);
						while (succLinkIt.hasNext()) {
							CIndividualLinkEdge* link = succLinkIt.next();
							CIndividualProcessNode* succIndi = link->getOppositeIndividual(individualNode);
							if (link->isLocalizationTagUpdated(calcAlgContext->getUsedProcessTagger())) {
								succIndi = mIndiProcNodeVec->getData(link->getOppositeIndividualID(individualNode));
							}
							if (succIndi->getLocalizationTag() > mDetLocalizationTag && !succIndi->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHED)
								|| succIndi->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALIDATED | CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALID)) {
								return checkPropagatedConceptsMissing(concept, conNegation, succIndi, conOperator, compGraphCachedIndiNode);
							}

						}



						if (individualNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFSYNCHRONIZEDBACKENNEIGHBOURDPARTIALEXPANSION)) {

							bool criticalMissingLink = false;
							visitMergedIndividualsBackendSynchronisationData(individualNode, [&](CIndividualProcessNode* baseIndiNode, CIndividualProcessNode* mergedDataIndiNode) -> bool {
								CIndividualNodeRepresentativeMemoryBackendCacheSynchronisationData* mergedBackendSyncData = (CIndividualNodeRepresentativeMemoryBackendCacheSynchronisationData*)mergedDataIndiNode->getIndividualBackendCacheSynchronisationData(false);
								if (mergedBackendSyncData) {
									CBackendRepresentativeMemoryCacheIndividualAssociationData* mergedAssocData = mergedBackendSyncData->getAssocitaionData();
									mBackendCacheHandler->visitNeighbourIndividualIdsForRole(mergedAssocData, conRole, [&](cint64 neighbourIndividualId, CBackendRepresentativeMemoryLabelCacheItem* neighbourRoleSetLabel, bool nondeterministic)->bool {


										CIndividualProcessNode* neighbourIndiNode = mIndiProcNodeVec->getData(-neighbourIndividualId);
										while (neighbourIndiNode && neighbourIndiNode->getMergedIntoIndividualNodeID() != neighbourIndiNode->getIndividualNodeID()) {
											neighbourIndiNode = mIndiProcNodeVec->getData(neighbourIndiNode->getMergedIntoIndividualNodeID());
										}


										if (!neighbourIndiNode || neighbourIndiNode->hasPartialProcessingRestrictionFlags(CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALIDATED | CIndividualProcessNode::PRFCOMPLETIONGRAPHCACHINGINVALID)) {

											CIndividualProcessNode* neighbourCompCachedIndiNode = mCompGraphCachedProcNodeVec->getData(-neighbourIndividualId);
											while (neighbourCompCachedIndiNode && neighbourCompCachedIndiNode->getMergedIntoIndividualNodeID() != neighbourCompCachedIndiNode->getIndividualNodeID()) {
												neighbourCompCachedIndiNode = mCompGraphCachedProcNodeVec->getData(neighbourCompCachedIndiNode->getMergedIntoIndividualNodeID());
											}

											if (neighbourCompCachedIndiNode && compGraphCachedIndiNode->hasRoleSuccessorToIndividual(conRole, neighbourCompCachedIndiNode, false)) {

												if (!neighbourIndiNode) {
													criticalMissingLink = true;
												} else if (!individualNode->hasRoleSuccessorToIndividual(conRole, neighbourIndiNode, false)) {
													if (checkPropagatedConceptsMissing(concept, conNegation, neighbourIndiNode, conOperator, neighbourCompCachedIndiNode)) {
														criticalMissingLink = true;
													}
												}


											}
										}

										return !criticalMissingLink;
									}, true, calcAlgContext);
								}

								return !criticalMissingLink;
							}, calcAlgContext);


							if (criticalMissingLink) {
								return true;
							}
						}
					}
					return true;
				}


				bool CCompletionGraphCacheHandler::checkPropagatedConceptsMissing(CConcept* concept, bool conNegation, CIndividualProcessNode* succIndi, CConceptOperator* conOperator, CIndividualProcessNode* compGraphCachedIndiNode) {
					CSortedNegLinker<CConcept*>* opConLinkerIt = concept->getOperandList();
					while (opConLinkerIt) {
						bool opNegated = opConLinkerIt->isNegated() ^ conNegation;
						CConcept* opCon = opConLinkerIt->getData();
						CReapplyConceptLabelSet* succConSet = succIndi->getReapplyConceptLabelSet(false);
						if (!succConSet || !succConSet->containsConcept(opCon, opNegated)) {
							return true;
						}
						if (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCF_PBINDAQALL | CConceptOperator::CCF_PBINDALL)) {
							CConceptPropagationBindingSetHash* compGraphCachedPropBindSetHash = compGraphCachedIndiNode->getConceptPropagationBindingSetHash(false);
							if (compGraphCachedPropBindSetHash) {
								CPropagationBindingSet* compGraphCachedPropBindSet = compGraphCachedPropBindSetHash->getPropagationBindingSet(concept, false);
								if (compGraphCachedPropBindSet) {
									CPropagationBindingMap* compGraphCachedPropBindMap = compGraphCachedPropBindSet->getPropagationBindingMap();
									if (!compGraphCachedPropBindMap->empty()) {
										CConceptPropagationBindingSetHash* succPropBindSetHash = succIndi->getConceptPropagationBindingSetHash(false);
										if (!succPropBindSetHash) {
											return true;
										}
										CPropagationBindingSet* succPropBindSet = succPropBindSetHash->getPropagationBindingSet(opCon, false);
										if (!succPropBindSet) {
											return true;
										}
										CPropagationBindingMap* succPropBindMap = succPropBindSet->getPropagationBindingMap();

										if (!compGraphCachedPropBindMap->isKeySubSetOf(succPropBindMap)) {
											return true;
										}
									}
								}
							}
						}
						if (conOperator->hasPartialOperatorCodeFlag(CConceptOperator::CCF_VARBINDAQALL | CConceptOperator::CCF_VARBINDALL)) {
							CConceptVariableBindingPathSetHash* compGraphCachedVarBindSetHash = compGraphCachedIndiNode->getConceptVariableBindingPathSetHash(false);
							if (compGraphCachedVarBindSetHash) {
								CVariableBindingPathSet* compGraphCachedVarBindSet = compGraphCachedVarBindSetHash->getVariableBindingPathSet(concept, false);
								if (compGraphCachedVarBindSet) {
									CVariableBindingPathMap* compGraphCachedVarBindMap = compGraphCachedVarBindSet->getVariableBindingPathMap();
									if (!compGraphCachedVarBindMap->empty()) {
										CConceptVariableBindingPathSetHash* succVarBindSetHash = succIndi->getConceptVariableBindingPathSetHash(false);
										if (!succVarBindSetHash) {
											return true;
										}
										CVariableBindingPathSet* succVarBindSet = succVarBindSetHash->getVariableBindingPathSet(opCon, false);
										if (!succVarBindSet) {
											return true;
										}
										CVariableBindingPathMap* succVarBindMap = succVarBindSet->getVariableBindingPathMap();

										if (!compGraphCachedVarBindMap->isKeySubSetOf(succVarBindMap)) {
											return true;
										}
									}
								}
							}
							CConceptRepresentativePropagationSetHash* compGraphCachedVarRepBindSetHash = compGraphCachedIndiNode->getConceptRepresentativePropagationSetHash(false);
							if (compGraphCachedVarRepBindSetHash) {
								CRepresentativePropagationSet* compGraphCachedVarRepBindSet = compGraphCachedVarRepBindSetHash->getRepresentativePropagationSet(concept, false);
								if (compGraphCachedVarRepBindSet) {
									CRepresentativePropagationMap* compGraphCachedVarRepBindMap = compGraphCachedVarRepBindSet->getRepresentativePropagationMap();
									if (!compGraphCachedVarRepBindMap->empty()) {
										CConceptRepresentativePropagationSetHash* succVarRepBindSetHash = succIndi->getConceptRepresentativePropagationSetHash(false);
										if (!succVarRepBindSetHash) {
											return true;
										}
										CRepresentativePropagationSet* succVarRepBindSet = succVarRepBindSetHash->getRepresentativePropagationSet(opCon, false);
										if (!succVarRepBindSet) {
											return true;
										}
										CRepresentativePropagationMap* succVarRepBindMap = succVarRepBindSet->getRepresentativePropagationMap();

										if (!compGraphCachedVarRepBindMap->isKeySubSetOf(succVarRepBindMap)) {
											return true;
										}
									}
								}
							}
						}
						opConLinkerIt = opConLinkerIt->getNext();
					}
					return false;
				}

			}; // end namespace Algorithm

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
