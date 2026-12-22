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

#ifndef KONCLUDE_REASONER_ONTOLOGY_CCONCEPTVERSIONREFERENCELINKINGTABLE_H
#define KONCLUDE_REASONER_ONTOLOGY_CCONCEPTVERSIONREFERENCELINKINGTABLE_H

// Libraries includes


// Namespace includes
#include "CConcept.h"
#include "CConceptReferenceLinking.h"


// Other includes
#include "Utilities/Memory/CMemoryAllocationManager.h"


// Logger includes
#include "Logger/CLogger.h"


namespace Konclude {

	using namespace Utilities::Memory;

	namespace Reasoner {

		namespace Ontology {

			/*! 
			 *
			 *		\class		CConceptVersionReferenceLinkingTable
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Reference linkings (saturation nodes, classification items) of one ontology version for the
			 *					concepts that it shares with the previous versions. The reference linking in the data of a shared
			 *					concept belongs to the version that has created the concept, which can still work on it.
			 *					The size is fixed, i.e., the entries never move and can be read while others are set.
			 *
			 */
			class CConceptVersionReferenceLinkingTable {
				// public methods
				public:
					//! Constructor
					CConceptVersionReferenceLinkingTable();

					CConceptVersionReferenceLinkingTable* initReferenceLinkingTable(cint64 conceptCount, CMemoryAllocationManager* memMan);

					bool hasConceptEntry(CConcept* concept);
					CConceptReferenceLinking* getConceptReferenceLinking(CConcept* concept);
					CConceptVersionReferenceLinkingTable* setConceptReferenceLinking(CConcept* concept, CConceptReferenceLinking* refLinking);

				// protected methods
				protected:

				// protected variables
				protected:
					cint64 mConceptCount;
					CConceptReferenceLinking** mRefLinkings;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_ONTOLOGY_CCONCEPTVERSIONREFERENCELINKINGTABLE_H
