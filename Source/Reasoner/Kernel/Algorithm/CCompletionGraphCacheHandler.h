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

#ifndef KONCLUDE_REASONER_KERNEL_ALGORITHM_CCOMPLETIONGRAPHCACHEHANDLER_H
#define KONCLUDE_REASONER_KERNEL_ALGORITHM_CCOMPLETIONGRAPHCACHEHANDLER_H

// Libraries includes
#include <QHash>
#include <QVector>


// Namespace includes
#include "AlgorithmSettings.h"
#include "CCalculationAlgorithmContext.h"
#include "CClashDescriptorFactory.h"
#include "CTrackedClashedDescriptor.h"
#include "CCalculationAlgorithmContextBase.h"
#include "CIndividualNodeBackendCacheHandler.h"

// Other includes
#include "Reasoner/Kernel/Process/CIndividualProcessNode.h"
#include "Reasoner/Kernel/Process/CClashedDependencyDescriptor.h"
#include "Reasoner/Kernel/Process/CIndividualNodeSatisfiableExpandingCacheStoringData.h"

#include "Reasoner/Kernel/Process/Dependency/CDependencyTrackPoint.h"

#include "Reasoner/Kernel/Task/CConsistenceTaskData.h"

#include "Context/CContextBase.h"

// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	using namespace Context;

	namespace Reasoner {

		namespace Kernel {

			using namespace Process;
			using namespace Dependency;
			using namespace Task;

			namespace Algorithm {

				/*! 
				 *
				 *		\class		CCompletionGraphCacheHandler
				 *		\author		Andreas Steigmiller
				 *		\version	0.1
				 *		\brief		TODO
				 *
				 */
				class CCompletionGraphCacheHandler {
					// public methods
					public:
						//! Constructor
						CCompletionGraphCacheHandler(CIndividualNodeBackendCacheHandler* backendCacheHandler);

						//! Destructor
						virtual ~CCompletionGraphCacheHandler();

						bool isIndividualNodeCompletionGraphConsistenceBlocked(CIndividualProcessNode* individualNode, bool& conceptSetExtended, CCalculationAlgorithmContext* calcAlgContext);
						bool isIndividualNodeCompletionGraphConsistencePresentNonBlocked(CIndividualProcessNode* individualNode, CCalculationAlgorithmContext* calcAlgContext);

						bool getReactivationIndividuals(CIndividualProcessNode* individualNode, CIndividualReactivationProcessingQueue* reactProcQueue, CCalculationAlgorithmContext* calcAlgContext);

						//! Inserts the nodes that share the cached state of the node through a merge in the cached graph (forced).
						bool getMergeDependentReactivationIndividuals(CIndividualProcessNode* individualNode, CIndividualReactivationProcessingQueue* reactProcQueue, CCalculationAlgorithmContext* calcAlgContext);

						//! Node vector of the deterministic graph (Gd), nullptr as long as no cached graph is loaded.
						CIndividualProcessNodeVector* getDeterministicNodeVector();

						//! Node vector of the cached non-deterministic model (Gn), nullptr as long as no cached graph is loaded.
						CIndividualProcessNodeVector* getCompletionGraphCachedNodeVector();

					// protected methods
					protected:
						bool testCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);
							

						bool testConceptLabelExtended(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);

						bool testConceptLabelSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);
						bool testDistinctSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);
						bool testMergingSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);
						bool testBindingSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);
						bool testNeighbourSubSetCompletionGraphCached(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CCalculationAlgorithmContext* calcAlgContext);

						bool addMergeDependentReactivationIndividuals(cint64 indiID, CIndividualProcessNode* compGraphCachedIndiNode, CIndividualReactivationProcessingQueue* reactProcQueue);
						bool addRepresentativeNodeReactivation(cint64 indiID, CIndividualReactivationProcessingQueue* reactProcQueue);
						bool addMergedNodesReactivation(cint64 indiID, CIndividualReactivationProcessingQueue* reactProcQueue);
						bool addPurgedSuccessorsReactivation(cint64 indiID, CIndividualReactivationProcessingQueue* reactProcQueue);
						//! The blockable nodes of the deterministic graph that the cached graph merged into the node, directly or through a chain of merges.
						const QVector<cint64>& getMergedBlockableNodeIDs(cint64 indiID);
						void buildMergedBlockableNodeIDsHash();

						//! Largest node id of the deterministic graph, including the nominal node with id 0.
						cint64 getDeterministicMaxIndividualNodeID();
						CIndividualProcessNode* getCompletionGraphCachedRepresentativeNode(cint64 indiID);
						CIndividualProcessNode* getCurrentRepresentativeNode(cint64 indiID);
						bool isCompletionGraphCachingInvalid(CIndividualProcessNode* indiNode);

						bool testCriticalConcept(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CConceptDescriptor* conDes, bool containedFlag, CCalculationAlgorithmContext* calcAlgContext);
						bool testCriticalB2AutomateTransitionOperands(CIndividualProcessNode* individualNode, CIndividualProcessNode* detSatIndiNode, CIndividualProcessNode* compGraphCachedIndiNode, CConcept* concept, bool conNegation, CCalculationAlgorithmContext* calcAlgContext);

						bool checkPropagatedConceptsMissing(CConcept* concept, bool conNegation, CIndividualProcessNode* succIndi, CConceptOperator* conOperator, CIndividualProcessNode* compGraphCachedIndiNode);

						bool addConnectedReactivationIndividuals(CIndividualProcessNode* compGraphCachedConnectedNode, CIndividualReactivationProcessingQueue* reactProcQueue, CCalculationAlgorithmContext* calcAlgContext);
						bool testCriticalExistentialWitnesses(CIndividualProcessNode* individualNode, CIndividualProcessNode* compGraphCachedIndiNode, CConcept* concept, bool conNegation, CCalculationAlgorithmContext* calcAlgContext);
						bool isExistentialWitnessSupported(CIndividualProcessNode* individualNode, CIndividualProcessNode* witnessCompGraphCachedNode, CConcept* concept, bool conNegation, CCalculationAlgorithmContext* calcAlgContext);
						bool hasWitnessQualification(CIndividualProcessNode* witnessNode, CConcept* concept, bool conNegation);
						bool hasCachedQualification(CIndividualProcessNode* compGraphCachedNode, CConcept* concept);
						bool testCriticalAtMostMergeGroups(CIndividualProcessNode* compGraphCachedIndiNode, CConcept* concept, bool conNegation);
						void visitCompletionGraphCachedMergeGroupMembers(CIndividualProcessNode* compGraphCachedRepNode, function<void(cint64 memberID)> visitFunc);
						bool isCompletionGraphCachedMergeGroupIntact(CIndividualProcessNode* compGraphCachedRepNode);
						bool isCurrentNodeCompletionGraphCacheValid(cint64 indiID);

						bool loadConsistenceModelData(CCalculationAlgorithmContext* calcAlgContext);


						bool visitMergedIndividualsBackendSynchronisationData(CIndividualProcessNode* indiNode, function<bool(CIndividualProcessNode* baseIndiNode, CIndividualProcessNode* mergedDataIndiNode)> visitFunc, CCalculationAlgorithmContext* calcAlgContext);


					// protected variables
					protected:
						CConcreteOntology* mLastOntology;
						bool mLastLoadedCachedCompletionGraph;
						bool mPreviousConsistencyCachedCompletionGraph;
						CSatisfiableCalculationTask* mCalcTask;
						CSatisfiableCalculationTask* mDetSatCalcTask;
						CSatisfiableCalculationTask* mCompGraphCachedCalcTask;
						CIndividualProcessNodeVector* mIndiProcNodeVec;
						CIndividualProcessNodeVector* mDetSatProcNodeVec;
						CIndividualProcessNodeVector* mCompGraphCachedProcNodeVec;
						cint64 mDetLocalizationTag;
						bool mIncrementalExpansionCaching;
						cint64 mCurrentIncrementalExpansionID;
						CConfiguration* mLastConfig;

						// the blockable nodes of the deterministic graph by the nodes of the cached graph into which they were merged (C11), built on
						// the first request for the loaded consistency model
						QHash< cint64,QVector<cint64> > mMergedBlockableNodeIDsHash;
						bool mMergedBlockableNodeIDsHashBuilt;
						QVector<cint64> mNoMergedBlockableNodeIDs;


						CIndividualNodeBackendCacheHandler* mBackendCacheHandler;


					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Algorithm

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_ALGORITHM_CCOMPLETIONGRAPHCACHEHANDLER_H
