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

#ifndef KONCLUDE_REASONER_KERNEL_PROCESS_CCONCEPTSATURATIONREFERENCELINKINGDATA_H
#define KONCLUDE_REASONER_KERNEL_PROCESS_CCONCEPTSATURATIONREFERENCELINKINGDATA_H

// Libraries includes


// Namespace includes
#include "OntologySettings.h"
#include "CConceptSatisfiableReferenceLinkingData.h"
#include "CReplacementData.h"


// Other includes
#include "Reasoner/Consistiser/CSaturationConceptReferenceLinking.h"

// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		using namespace Consistiser;

		namespace Ontology {

			/*! 
			 *
			 *		\class		CConceptSaturationReferenceLinkingData
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		TODO
			 *
			 */
			class CConceptSaturationReferenceLinkingData : public CConceptSatisfiableReferenceLinkingData {
				// public methods
				public:
					//! Constructor
					CConceptSaturationReferenceLinkingData();


					CSaturationConceptReferenceLinking* getPositiveConceptSaturationReferenceLinkingData();
					CConceptSaturationReferenceLinkingData* setPositiveSaturationReferenceLinkingData(CSaturationConceptReferenceLinking* satConRefLinking);

					CSaturationConceptReferenceLinking* getNegativeConceptSaturationReferenceLinkingData();
					CConceptSaturationReferenceLinkingData* setNegativeSaturationReferenceLinkingData(CSaturationConceptReferenceLinking* satConRefLinking);

					CConceptSaturationReferenceLinkingData* setSaturationReferenceLinkingData(CSaturationConceptReferenceLinking* satConRefLinking, bool negated);
					CSaturationConceptReferenceLinking* getConceptSaturationReferenceLinkingData(bool negated);

					CSaturationConceptReferenceLinking* getExistentialSuccessorConceptSaturationReferenceLinkingData();
					CConceptSaturationReferenceLinkingData* setExistentialSuccessorConceptSaturationReferenceLinkingData(CSaturationConceptReferenceLinking* satConRefLinking);

					//! Concepts that are in the saturated labels of all disjuncts of the concept. They depend on the assertions of the ontology
					//! version, i.e., they are not part of the replacement data of the concept, which is shared by the versions.
					CXNegLinker<CConcept*>* getCommonDisjunctConceptLinker();
					CConceptSaturationReferenceLinkingData* addCommonDisjunctConceptLinker(CXNegLinker<CConcept*>* conLinker);

				// protected methods
				protected:

				// protected variables
				protected:
					CSaturationConceptReferenceLinking* mPositiveSatConRefLinking;
					CSaturationConceptReferenceLinking* mNegativeSatConRefLinking;
					CSaturationConceptReferenceLinking* mExistentialSuccessorSatConRefLinking;
					CXNegLinker<CConcept*>* mCommonDisjunctConceptLinker;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_PROCESS_CCONCEPTSATURATIONREFERENCELINKINGDATA_H
