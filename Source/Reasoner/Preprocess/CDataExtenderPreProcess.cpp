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

#include "CDataExtenderPreProcess.h"


namespace Konclude {

	namespace Reasoner {

		namespace Preprocess {


			CDataExtenderPreProcess::CDataExtenderPreProcess() {
				mOntology = nullptr;
				mLastConceptId = 0;
			}


			CDataExtenderPreProcess::~CDataExtenderPreProcess() {
			}


			CConcreteOntology *CDataExtenderPreProcess::preprocess(CConcreteOntology *ontology, CPreProcessContext* context) {
				mOntology = ontology;

				bool skipForELOntologies = CConfigDataReader::readConfigBoolean(context->getConfiguration(),"Konclude.Calculation.Preprocessing.ProcessingDataExtender.SkipForELFragment",true);
				bool nonELConstructsUsed = ontology->getDataBoxes()->getExpressionDataBoxMapping()->getBuildConstructFlags()->isNonELConstructUsed();

				CMBox *mBox = ontology->getDataBoxes()->getMBox();
				CTBox *tBox = ontology->getDataBoxes()->getTBox();
				CRBox *rBox = ontology->getDataBoxes()->getRBox();
				CABox *aBox = ontology->getDataBoxes()->getABox();

				CConceptVector* conceptVector = tBox->getConceptVector();
				CRoleVector* roleVector = rBox->getRoleVector();
				CIndividualVector* indiVector = aBox->getIndividualVector();
				CBranchingTriggerVector* branchTriggVec = mBox->getBranchingTriggerVector();
				CImplicationReplacementVector* impRepVec = mBox->getImplicationReplacementVector();

				CRoleVector *roles = rBox->getRoleVector();

				CConcept *topConcept = conceptVector->getLocalData(1);

				mMemMan = ontology->getDataBoxes()->getBoxContext()->getMemoryAllocationManager();


				mStatConceptDataExtended = 0;
				mStatRoleDataExtended = 0;
				mStatIndiDataExtended = 0;


				cint64 roleCount = rBox->getRoleCount();
				for (cint64 roleIdx = 0; roleIdx < roleCount; ++roleIdx) {
					CRole* role = roleVector->getLocalData(roleIdx);
					if (role) {
						if (!role->hasRoleData()) {
							CRoleProcessData* roleData = CObjectAllocator< CRoleProcessData >::allocateAndConstruct(mMemMan);
							roleData->initRoleProcessExtensionData();
							role->setRoleData(roleData);
							++mStatRoleDataExtended;
						}
					}
				}

				cint64 indiCount = aBox->getIndividualCount();
				for (cint64 indiIdx = 0; indiIdx < indiCount; ++indiIdx) {
					CIndividual* indi = indiVector->getLocalData(indiIdx);
					if (indi) {
						if (!indi->hasIndividualData()) {
							CIndividualProcessData* indiData = CObjectAllocator< CIndividualProcessData >::allocateAndConstruct(mMemMan);
							indiData->initIndividualProcessExtensionData();
							indi->setIndividualData(indiData);
							++mStatIndiDataExtended;
						}
					}
				}


				cint64 conCount = tBox->getConceptCount();
				for (cint64 conIdx = mLastConceptId; conIdx < conCount; ++conIdx) {
					CConcept* concept = conceptVector->getLocalData(conIdx);
					if (concept) {
						if (!concept->hasConceptData()) {
							CConceptProcessData* conceptData = CObjectAllocator< CConceptProcessData >::allocateAndConstruct(mMemMan);
							if (nonELConstructsUsed || !skipForELOntologies) {
								conceptData->initConceptProcessExtensionData(branchTriggVec->getData(conIdx),impRepVec->getData(conIdx));
							} else {
								conceptData->initConceptProcessExtensionData(nullptr,nullptr);
							}
							concept->setConceptData(conceptData);
							++mStatConceptDataExtended;
						}
					}
				}
				markCardinalityQualificationConcepts(conceptVector,mLastConceptId,conCount);
				mLastConceptId = conCount;

				LOG(INFO,"::Konclude::Reasoner::Preprocess::ProcessDataExtender",logTr("Extended %1 concepts and %2 roles for processing.").arg(mStatConceptDataExtended).arg(mStatRoleDataExtended),this);
				return ontology;
			}


			CConcreteOntology* CDataExtenderPreProcess::continuePreprocessing() {
				if (mOntology) {
					CMBox *mBox = mOntology->getDataBoxes()->getMBox();
					CTBox *tBox = mOntology->getDataBoxes()->getTBox();

					CBranchingTriggerVector* branchTriggVec = mBox->getBranchingTriggerVector();
					CImplicationReplacementVector* impRepVec = mBox->getImplicationReplacementVector();

					CConceptVector* conceptVector = tBox->getConceptVector();
					cint64 conCount = tBox->getConceptCount();
					for (cint64 conIdx = mLastConceptId; conIdx < conCount; ++conIdx) {
						CConcept* concept = conceptVector->getLocalData(conIdx);
						if (concept) {
							if (!concept->hasConceptData()) {
								CConceptProcessData* conceptData = CObjectAllocator< CConceptProcessData >::allocateAndConstruct(mMemMan);
								conceptData->initConceptProcessExtensionData(branchTriggVec->getData(conIdx), impRepVec->getData(conIdx));
								concept->setConceptData(conceptData);
								++mStatConceptDataExtended;
							}
						}
					}
					markCardinalityQualificationConcepts(conceptVector,mLastConceptId,conCount);
					mLastConceptId = conCount;

				}
				return mOntology;
			}


			void CDataExtenderPreProcess::markCardinalityQualificationConcepts(CConceptVector* conceptVector, cint64 firstConceptId, cint64 lastConceptId) {
				// A neighbour that is only represented by the backend cache is not expanded as long as the concepts added to an individual
				// cannot influence it, but a concept that implies the qualification of the neighbour's cardinality restriction changes which
				// neighbours the restriction counts. The qualifications and their conjuncts and disjuncts are marked for this test.
				QList<CConcept*> markingList;
				for (cint64 conIdx = firstConceptId; conIdx < lastConceptId; ++conIdx) {
					CConcept* concept = conceptVector->getLocalData(conIdx);
					if (concept && (concept->getOperatorCode() == CCATMOST || concept->getOperatorCode() == CCATLEAST)) {
						for (CSortedNegLinker<CConcept*>* opLinkerIt = concept->getOperandList(); opLinkerIt; opLinkerIt = opLinkerIt->getNext()) {
							markingList.append(opLinkerIt->getData());
						}
					}
				}
				while (!markingList.isEmpty()) {
					CConcept* concept = markingList.takeFirst();
					CConceptProcessData* conceptData = (CConceptProcessData*)concept->getConceptData();
					if (conceptData && !conceptData->isCardinalityQualificationConcept()) {
						conceptData->setCardinalityQualificationConcept(true);
						cint64 opCode = concept->getOperatorCode();
						if (opCode == CCAND || opCode == CCOR) {
							for (CSortedNegLinker<CConcept*>* opLinkerIt = concept->getOperandList(); opLinkerIt; opLinkerIt = opLinkerIt->getNext()) {
								markingList.append(opLinkerIt->getData());
							}
						}
					}
				}
			}




		}; // end namespace Preprocess

	}; // end namespace Reasoner

}; // end namespace Konclude
