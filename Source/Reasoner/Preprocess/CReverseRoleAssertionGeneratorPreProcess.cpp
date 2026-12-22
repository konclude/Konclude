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

#include "CReverseRoleAssertionGeneratorPreProcess.h"


namespace Konclude {

	namespace Reasoner {

		namespace Preprocess {


			CReverseRoleAssertionGeneratorPreProcess::CReverseRoleAssertionGeneratorPreProcess() {
			}


			CReverseRoleAssertionGeneratorPreProcess::~CReverseRoleAssertionGeneratorPreProcess() {
			}



			CConcreteOntology *CReverseRoleAssertionGeneratorPreProcess::preprocess(CConcreteOntology *ontology, CPreProcessContext* context) {


				CTBox* tbox = ontology->getDataBoxes()->getTBox();
				CABox *abox = ontology->getDataBoxes()->getABox();
				CRBox *rbox = ontology->getDataBoxes()->getRBox();
				CMBox *mbox = ontology->getDataBoxes()->getMBox();

				mBoxMemMan = CContext::getMemoryAllocationManager(ontology->getDataBoxes()->getBoxContext());

				mConVec = tbox->getConceptVector();
				cint64 conceptCount = mConVec->getItemCount();

				mRoleVec = rbox->getRoleVector();
				cint64 roleCount = rbox->getRoleCount();


				mIndiVec = abox->getIndividualVector(false);
				if (mIndiVec) {
					cint64 indiCount = mIndiVec->getItemCount();

					if (indiCount > 0) {

						// all individuals belong to this ontology version, see CIndividualLocalizationPreProcess
						for (qint64 i = 0; i < indiCount; ++i) {
							CIndividual* indi = mIndiVec->getLocalData(i);

							if (indi) {
								for (CRoleAssertionLinker* roleAssLinkerIt = indi->getAssertionRoleLinker(); roleAssLinkerIt; roleAssLinkerIt = roleAssLinkerIt->getNext()) {
									CIndividual* otherIndi = roleAssLinkerIt->getIndividual();
									CReverseRoleAssertionLinker* revAssLinker = CObjectAllocator<CReverseRoleAssertionLinker>::allocateAndConstruct(mBoxMemMan);
									revAssLinker->initReverseRoleAssertionLinker(roleAssLinkerIt,indi);
									otherIndi->addReverseAssertionRoleLinker(revAssLinker);
								}
							}
						}

					}
				}



				return ontology;
			}



		}; // end namespace Preprocess

	}; // end namespace Reasoner

}; // end namespace Konclude
