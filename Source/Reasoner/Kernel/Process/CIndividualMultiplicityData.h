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

#ifndef KONCLUDE_REASONER_KERNEL_PROCESS_CINDIVIDUALMULTIPLICITYDATA_H
#define KONCLUDE_REASONER_KERNEL_PROCESS_CINDIVIDUALMULTIPLICITYDATA_H

// Libraries includes


// Namespace includes
#include "ProcessSettings.h"


// Other includes
#include "Reasoner/Ontology/CConcept.h"


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		using namespace Ontology;

		namespace Kernel {

			namespace Process {

				/*!
				 *
				 *		\class		CIndividualMultiplicityData
				 *		\author		Andreas Steigmiller
				 *		\version	0.1
				 *		\brief		Marks an individual node that stands for a number of pairwise distinct individuals
				 *
				 *		A multiplicity node is created by the at-least rule instead of the explicit distinct successors when nothing
				 *		counts these successors. All represented individuals have the same label and the same successors, i.e., the
				 *		node is a valid representation as long as no at-most restriction, functionality or nominal counts them. The
				 *		data is a value of the node (copied with it), it refers only to the ontology, i.e., it stays valid for copies
				 *		of the node in other tasks and caches. The dependency of the represented individuals is the dependency of the
				 *		node, the at-least restriction is found again in the label of the ancestor.
				 *
				 */
				class CIndividualMultiplicityData {
					// public methods
					public:
						//! Constructor
						CIndividualMultiplicityData();

						CIndividualMultiplicityData* initMultiplicityData(cint64 multiplicity, CConcept* originConcept, bool originConceptNegated);
						CIndividualMultiplicityData* clearMultiplicityData();

						//! Number of pairwise distinct individuals represented by the node, at least two, 0 for an ordinary node; for a variable
						//! node the current value (at least one) that satisfies the number restrictions of its predecessor
						cint64 getMultiplicity();
						bool hasMultiplicity();
						CIndividualMultiplicityData* setMultiplicity(cint64 multiplicity);

						//! Whether the number of individuals is not fixed, i.e., it is chosen by the multiplicity shift check of the predecessor
						//! among the values that satisfy its number restrictions, and it can be 1
						bool isVariableMultiplicity();
						CIndividualMultiplicityData* setVariableMultiplicity(bool variable);

						//! The at-least restriction (possibly a negated at-most restriction) of the ancestor that created the node
						CConcept* getOriginConcept();
						bool isOriginConceptNegated();

						//! Whether the node is the result of merging several multiplicity nodes piece by piece, i.e., its label cannot be derived again
						//! from the origin concept
						bool hasMergedPieces();
						CIndividualMultiplicityData* setMergedPieces(bool mergedPieces);

						//! Whether the at-least restrictions of the node itself create explicitly distinct successors, i.e., the node has given up the
						//! multiplicity successors since a nominal or another node identifies its neighbours (kept by clearMultiplicityData)
						bool hasExplicitSuccessors();
						CIndividualMultiplicityData* setExplicitSuccessors(bool explicitSuccessors);

					// protected methods
					protected:

					// protected variables
					protected:
						cint64 mMultiplicity;
						CConcept* mOriginConcept;
						bool mOriginConceptNegated;
						bool mMergedPieces;
						bool mVariableMultiplicity;
						bool mExplicitSuccessors;

					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_PROCESS_CINDIVIDUALMULTIPLICITYDATA_H
