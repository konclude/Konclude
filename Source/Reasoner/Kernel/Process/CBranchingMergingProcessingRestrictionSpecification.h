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

#ifndef KONCLUDE_REASONER_KERNEL_PROCESS_CBRANCHINGMERGINGPROCESSINGRESTRICTIONSPECIFICATION_H
#define KONCLUDE_REASONER_KERNEL_PROCESS_CBRANCHINGMERGINGPROCESSINGRESTRICTIONSPECIFICATION_H

// Libraries includes


// Namespace includes
#include "ProcessSettings.h"
#include "CProcessContext.h"
#include "CProcessingRestrictionSpecification.h"
#include "CBranchingMergingIndividualNodeCandidateLinker.h"
#include "CIndividualProcessNode.h"
#include "CDependencyTracker.h"

// Other includes
#include "Utilities/Memory/CObjectParameterizingAllocator.h"

// Logger includes
#include "Logger/CLogger.h"

#include <iostream>
using namespace std;

namespace Konclude {

	using namespace Utilities::Memory;

	namespace Reasoner {

		namespace Kernel {

			namespace Process {

				/*! 
				 *
				 *		\class		CBranchingMergingProcessingRestrictionSpecification
				 *		\author		Andreas Steigmiller
				 *		\version	0.1
				 *		\brief		TODO
				 *
				 */
				class CBranchingMergingProcessingRestrictionSpecification : public CProcessingRestrictionSpecification, public CDependencyTracker {
					// public methods
					public:
						//! Which parts of a multiplicity candidate and a slot node share individuals: both whole, a piece of the candidate with the
						//! whole slot, the whole candidate with a piece of the slot, a piece of each, or none (the candidate is distinct from the slot)
						enum MULTIPLICITYMERGINGSTRUCTURE { MMSNONE = 0, MMSWHOLEWHOLE = 1, MMSCANDIDATEPIECESLOTWHOLE = 2, MMSCANDIDATEWHOLESLOTPIECE = 3, MMSPIECEPIECE = 4, MMSDISTINCT = 5 };

						//! Constructor
						CBranchingMergingProcessingRestrictionSpecification(CProcessContext* processContext = nullptr);

						CBranchingMergingProcessingRestrictionSpecification* initBranchingMergingProcessingRestriction(CBranchingMergingProcessingRestrictionSpecification* prevRest = nullptr);
					
						CPROCESSSET<cint64>* getDistinctMergedNodesSet(bool create = true);

						CBranchingMergingIndividualNodeCandidateLinker* getMergingCandidateNodeLinker();
						CBranchingMergingIndividualNodeCandidateLinker* getNominalMergingCandidateNodeLinker();
						CBranchingMergingIndividualNodeCandidateLinker* takeNextMergingCandidateNodeLinker();
						CBranchingMergingProcessingRestrictionSpecification* addMergingCandidateNodeLinker(CBranchingMergingIndividualNodeCandidateLinker* linker);


						CBranchingMergingIndividualNodeCandidateLinker* getMergingInitializationCandidateNodeLinker();
						CBranchingMergingIndividualNodeCandidateLinker* takeNextMergingInitializationCandidateNodeLinker();
						CBranchingMergingProcessingRestrictionSpecification* addMergingInitializationCandidateNodeLinker(CBranchingMergingIndividualNodeCandidateLinker* linker);


						CBranchingMergingIndividualNodeCandidateLinker* getOnlyPosQualifyCandidateNodeLinker();
						CBranchingMergingProcessingRestrictionSpecification* addOnlyPosQualifyCandidateNodeLinker(CBranchingMergingIndividualNodeCandidateLinker* linker);
						CBranchingMergingProcessingRestrictionSpecification* clearOnlyPosQualifyCandidateNodeLinker();

						CBranchingMergingIndividualNodeCandidateLinker* getOnlyNegQualifyCandidateNodeLinker();
						CBranchingMergingProcessingRestrictionSpecification* addOnlyNegQualifyCandidateNodeLinker(CBranchingMergingIndividualNodeCandidateLinker* linker);
						CBranchingMergingProcessingRestrictionSpecification* clearOnlyNegQualifyCandidateNodeLinker();

						CBranchingMergingIndividualNodeCandidateLinker* getBothQualifyCandidateNodeLinker();
						CBranchingMergingProcessingRestrictionSpecification* addBothQualifyCandidateNodeLinker(CBranchingMergingIndividualNodeCandidateLinker* linker);
						CBranchingMergingProcessingRestrictionSpecification* setBothQualifyCandidateNodeLinker(CBranchingMergingIndividualNodeCandidateLinker* linker);

						CBranchingMergingProcessingRestrictionSpecification* addDistinctMergedNode(cint64 mergedIndiNode);
						CBranchingMergingProcessingRestrictionSpecification* removeDistinctMergedNode(cint64 mergedIndiNode);


						cint64 getRemainingLinkerMergingCandidateIndividualNodeCount();
						CBranchingMergingProcessingRestrictionSpecification* setRemainingLinkerMergingCandidateIndividualNodeCount(cint64 remainingCanidateCount);

						cint64 getRemainingValidMergingCandidateIndividualNodeCount();
						CBranchingMergingProcessingRestrictionSpecification* setRemainingValidMergingCandidateIndividualNodeCount(cint64 remainingCanidateCount);
						CBranchingMergingProcessingRestrictionSpecification* incRemainingValidMergingCandidateIndividualNodeCount();

						bool hasValidRemainingMergingCandidates();

						CIndividualLinkEdge* getLastIndividualLink();
						CBranchingMergingProcessingRestrictionSpecification* setLastIndividualLink(CIndividualLinkEdge* indiLink);

						bool hasRemainingMergingCandidates();
						bool hasMergingInitializationCandidates();
						bool hasRemainingMergingInitializationCandidates();


						CBranchingMergingProcessingRestrictionSpecification* setDistinctSetFixed(bool fixed);
						bool isDistinctSetFixed();

						CBranchingMergingProcessingRestrictionSpecification* setRemainingNominalCreationCount(cint64 nomCount);
						CBranchingMergingProcessingRestrictionSpecification* decRemainingNominalCreationCount(cint64 decCount = 1);
						cint64 getRemainingNominalCreationCount();


						bool hasAddedBlockablePredecessorMergingNodeCandidate();
						CDependencyTrackPoint* getAddedBlockablePredecessorDependencyTrackPoint();



						CBranchingMergingProcessingRestrictionSpecification* initMergingDependencyNode(CNonDeterministicDependencyNode* depNode);
						CNonDeterministicDependencyNode* getMergingDependencyNode();

						CBranchingMergingProcessingRestrictionSpecification* setMultipleMergingNodesInitializationClashesDescriptors(CClashedDependencyDescriptor* clashes);
						CClashedDependencyDescriptor* getMultipleMergingNodesInitializationClashesDescriptors();

						CBranchingMergingProcessingRestrictionSpecification* setMergingNodesInitializationClashesDescriptors(CClashedDependencyDescriptor* clashes);
						CClashedDependencyDescriptor* getMergingNodesInitializationClashesDescriptors();

						//bool addIndividualToContainer(cint64 container, cint64 individual);
						//void printIndividualContainer();


						bool isDistinctSetNodeRelocated();
						CBranchingMergingProcessingRestrictionSpecification* setDistinctSetNodeRelocated(bool distinctSetNodeRelocated);

						bool isQualificationChoiceDeferred();
						CBranchingMergingProcessingRestrictionSpecification* setQualificationChoiceDeferred(bool deferred);

						bool hasSuccessorChoiceTriggeringInstalled();
						CBranchingMergingProcessingRestrictionSpecification* setSuccessorChoiceTriggeringInstalled(bool succChoiceTriggeringInstalled);

						cint64 getSuccessorChoiceTriggeringInstalledCount();
						CBranchingMergingProcessingRestrictionSpecification* incSuccessorChoiceTriggeringInstalledCount(cint64 count = 1);
						CBranchingMergingProcessingRestrictionSpecification* decSuccessorChoiceTriggeringInstalledCount(cint64 count = 1);

						CXLinker<CIndividualLinkEdge*>* getLastCheckedSuccessorChoiceTriggerLinker();
						CBranchingMergingProcessingRestrictionSpecification* setLastCheckedSuccessorChoiceTriggerLinker(CXLinker<CIndividualLinkEdge*>* indiLinker);

						//! The range for the number of individuals of a multiplicity candidate that are merged into the individuals of a slot node,
						//! chosen by a branch, the candidate is taken again in the branch and the range restricts its next merging step
						CBranchingMergingProcessingRestrictionSpecification* setMultiplicityMergingCountRange(cint64 candidateNodeID, cint64 slotNodeID, cint64 minCount, cint64 maxCount);
						CBranchingMergingProcessingRestrictionSpecification* clearMultiplicityMergingCountRange();
						bool hasMultiplicityMergingCountRange(cint64 candidateNodeID, cint64 slotNodeID);
						cint64 getMultiplicityMergingMinimumCount();
						cint64 getMultiplicityMergingMaximumCount();

						//! The structure chosen by a branch for a multiplicity candidate and a slot node, the candidate is taken again in the branch
						//! and its next merging step builds this structure, the numbers of individuals are chosen by the multiplicity shift check
						CBranchingMergingProcessingRestrictionSpecification* setMultiplicityMergingStructure(cint64 candidateNodeID, cint64 slotNodeID, MULTIPLICITYMERGINGSTRUCTURE structure);
						bool hasMultiplicityMergingStructure(cint64 candidateNodeID, cint64 slotNodeID);
						MULTIPLICITYMERGINGSTRUCTURE getMultiplicityMergingStructure();


					// protected methods
					protected:
						CPROCESSSET<cint64>* createLocalizedDistinctMergedNodeSet();

					// protected variables
					protected:
						//QStringList mList;
						cint64 mRemainingNominalCreationCount;
						CIndividualLinkEdge* mIndiLink;
						cint64 mRemainingLinkerMergingCandidateIndiNodeCount;
						cint64 mRemainingValidMergingCandidateIndiNodeCount;
						bool mDistinctSetFixed;
						bool mHasMergingInitCandidates;
						CPROCESSSET<cint64>* mDistinctMergedNodesSet;
						CPROCESSSET<cint64>* mLastDistinctMergedNodesSet;
						CBranchingMergingIndividualNodeCandidateLinker* mNominalMergingNodesLinker;
						CBranchingMergingIndividualNodeCandidateLinker* mMergingNodesLinker;
						CBranchingMergingIndividualNodeCandidateLinker* mMergingInitNodesLinker;
						CBranchingMergingIndividualNodeCandidateLinker* mOnlyPosQualifyNodesLinker;
						CBranchingMergingIndividualNodeCandidateLinker* mOnlyNegQualifyNodesLinker;
						CBranchingMergingIndividualNodeCandidateLinker* mBothQualifyNodesLinker;
						CNonDeterministicDependencyNode* mMergingDependencyNode;
						CClashedDependencyDescriptor* mInitMergingNodesClashes;
						CClashedDependencyDescriptor* mMultipleInitMergingNodesClashes;
						CProcessContext* mProcessContext;
						bool mAddedBlockablePredMergingNodeCandidate;
						CDependencyTrackPoint* mAddedBlockablePredDepTrackPoint;

						bool mDistinctSetNodeRelocated;

						bool mSuccChoiceTriggeringInstalled;
						cint64 mSuccChoiceTriggeringInstalledCount;
						CXLinker<CIndividualLinkEdge*>* mLastCheckedSuccChoiceTriggerLinker;
						bool mQualificationChoiceDeferred;

						bool mHasMultiplicityMergingCountRange;
						cint64 mMultiplicityMergingCandidateNodeID;
						cint64 mMultiplicityMergingSlotNodeID;
						cint64 mMultiplicityMergingMinCount;
						cint64 mMultiplicityMergingMaxCount;
						MULTIPLICITYMERGINGSTRUCTURE mMultiplicityMergingStructure;



					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_PROCESS_CBRANCHINGMERGINGPROCESSINGRESTRICTIONSPECIFICATION_H
