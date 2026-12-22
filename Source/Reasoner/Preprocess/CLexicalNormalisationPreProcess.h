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

#ifndef KONCLUDE_REASONER_PREPROCESS_CLEXICALNORMALISATIONPREPROCESS_H
#define KONCLUDE_REASONER_PREPROCESS_CLEXICALNORMALISATIONPREPROCESS_H

// Libraries includes


// Namespace includes
#include "CConcreteOntologyContinuablePreProcess.h"
#include "CConceptUnambiguousHasher.h"


// Other includes
#include "Utilities/CHashableIntConvertedNTuble.hpp"
#include "Utilities/CMemoryManager.hpp"
#include "Utilities/CDynamicExpandingMemoryManager.hpp"


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Preprocess {

			/*! 
			 *
			 *		\class		CLexicalNormalisationPreProcess
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Not thread safe
			 *
			 */
			class CLexicalNormalisationPreProcess : public CConcreteOntologyContinuablePreProcess {
				// public methods
				public:
					//! Constructor
					CLexicalNormalisationPreProcess();

					//! Destructor
					virtual ~CLexicalNormalisationPreProcess();

					virtual CConcreteOntology *preprocess(CConcreteOntology *ontology, CPreProcessContext* context);
					virtual CConcreteOntology* continuePreprocessing();


				// protected methods
				protected:
					void negateOperandConcepts(CConcept *concept, int firstNegationOperand = 0);
					//! Returns true if the concept has been negated by this normalisation, i.e. if existing links to it must be corrected.
					bool isNegationCorrectionRequired(CConcept* concept);
					void addNormalizeConcept(CConcept *concept);
					void normalizeListedConcepts();
					void normalizeConcept(CConcept *concept, bool isLocal);

					CConceptUnambiguousHasher getConceptHasher(CConcept *concept);
					CSortedNegLinker<CConcept*>* resortConceptLinkersByTagging(CSortedNegLinker<CConcept*>* conceptLinkers);

				// private methods
				private:

				// private variables
				private:
					CConcept *topConcept;
					QHash<CConceptUnambiguousHasher,CConcept*>* replacementHash;
					QHash< CConcept*,QPair<bool,CConcept*> >* conceptReplaceHash;
					/*! concepts by tag: sets of concept pointers cost a hash operation per visited operand, about
					 *  a seventh of the preprocessing of SNOMED CT */
					class CConceptTagFlags {
						public:
							bool contains(CConcept* concept) const {
								cint64 tag = concept->getConceptTag();
								return tag < mFlags.size() && mFlags.at(tag);
							}
							void insert(CConcept* concept) {
								cint64 tag = concept->getConceptTag();
								if (tag >= mFlags.size()) {
									mFlags.resize((int)qMax<cint64>(tag + 1, (cint64)mFlags.size() * 2));
								}
								mFlags[tag] = 1;
							}
						private:
							QVector<quint8> mFlags;
					};
					CConceptTagFlags* processedSet;
					//! the tags of the concepts in conceptReplaceHash, which only few are, so that the others need no lookup
					CConceptTagFlags* replacedConceptFlags;
					CConceptTagFlags* mNegatedConceptFlags;
					QList<CConcept*>* processingList;

					CMemoryAllocationManager* mBoxMemMan;

					CConceptVector *concepts;
					CRoleVector *roles;
					CIndividualVector *individuals;


			};

		}; // end namespace Preprocess

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_PREPROCESS_CLEXICALNORMALISATIONPREPROCESS_H
