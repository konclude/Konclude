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

#include "CConceptVersionReferenceLinkingTable.h"


namespace Konclude {

	namespace Reasoner {

		namespace Ontology {


			CConceptVersionReferenceLinkingTable::CConceptVersionReferenceLinkingTable() {
				mConceptCount = 0;
				mRefLinkings = nullptr;
			}


			CConceptVersionReferenceLinkingTable* CConceptVersionReferenceLinkingTable::initReferenceLinkingTable(cint64 conceptCount, CMemoryAllocationManager* memMan) {
				mConceptCount = conceptCount;
				mRefLinkings = nullptr;
				if (conceptCount > 0) {
					mRefLinkings = (CConceptReferenceLinking**)memMan->allocate(sizeof(CConceptReferenceLinking*)*conceptCount);
					for (cint64 i = 0; i < conceptCount; ++i) {
						mRefLinkings[i] = nullptr;
					}
				}
				return this;
			}


			bool CConceptVersionReferenceLinkingTable::hasConceptEntry(CConcept* concept) {
				cint64 conTag = concept->getConceptTag();
				return conTag >= 0 && conTag < mConceptCount;
			}


			CConceptReferenceLinking* CConceptVersionReferenceLinkingTable::getConceptReferenceLinking(CConcept* concept) {
				return mRefLinkings[concept->getConceptTag()];
			}


			CConceptVersionReferenceLinkingTable* CConceptVersionReferenceLinkingTable::setConceptReferenceLinking(CConcept* concept, CConceptReferenceLinking* refLinking) {
				mRefLinkings[concept->getConceptTag()] = refLinking;
				return this;
			}


		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude
