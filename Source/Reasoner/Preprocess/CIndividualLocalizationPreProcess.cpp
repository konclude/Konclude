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

#include "CIndividualLocalizationPreProcess.h"


namespace Konclude {

	namespace Reasoner {

		namespace Preprocess {


			CIndividualLocalizationPreProcess::CIndividualLocalizationPreProcess() {
			}


			CIndividualLocalizationPreProcess::~CIndividualLocalizationPreProcess() {
			}



			CConcreteOntology* CIndividualLocalizationPreProcess::preprocess(CConcreteOntology* ontology, CPreProcessContext* context) {
				CIndividualVector* indiVec = ontology->getDataBoxes()->getABox()->getIndividualVector(false);
				if (indiVec && !ontology->getDataBoxes()->isInitialBuild()) {
					cint64 indiCount = indiVec->getItemCount();
					for (cint64 i = 0; i < indiCount; ++i) {
						CIndividual* indi = indiVec->getData(i);
						if (indi) {
							localizeIndividual(indi,indiVec,ontology);
						}
					}
					for (cint64 i = 0; i < indiCount; ++i) {
						CIndividual* indi = indiVec->getLocalData(i);
						if (indi) {
							updateRoleAssertions(indi,indiVec);
						}
					}
				}
				return ontology;
			}



			void CIndividualLocalizationPreProcess::localizeIndividual(CIndividual* individual, CIndividualVector* indiVec, CConcreteOntology* ontology) {
				cint64 indiID = individual->getIndividualID();
				if (!indiVec->hasLocalData(indiID)) {
					CConceptRoleIndividualLocator::getLocatedIndividual(individual,ontology);
				} else {
					// built again by the builder due to changed assertions
					CIndividual* prevIndividual = indiVec->getReferenceData(indiID);
					if (prevIndividual && !individual->getIndividualNominalConcept()) {
						individual->setIndividualNominalConcept(prevIndividual->getIndividualNominalConcept());
					}
				}
			}



			void CIndividualLocalizationPreProcess::updateRoleAssertions(CIndividual* individual, CIndividualVector* indiVec) {
				for (CRoleAssertionLinker* roleAssLinkerIt = individual->getAssertionRoleLinker(); roleAssLinkerIt; roleAssLinkerIt = roleAssLinkerIt->getNext()) {
					CIndividual* locOtherIndi = indiVec->getLocalData(roleAssLinkerIt->getIndividual()->getIndividualID());
					if (locOtherIndi) {
						roleAssLinkerIt->setIndividual(locOtherIndi);
					}
				}
			}



		}; // end namespace Preprocess

	}; // end namespace Reasoner

}; // end namespace Konclude
