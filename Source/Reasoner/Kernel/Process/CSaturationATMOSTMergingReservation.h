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

#ifndef KONCLUDE_REASONER_KERNEL_PROCESS_CSATURATIONATMOSTMERGINGRESERVATION_H
#define KONCLUDE_REASONER_KERNEL_PROCESS_CSATURATIONATMOSTMERGINGRESERVATION_H

// Libraries includes
#include <QPair>


// Namespace includes
#include "ProcessSettings.h"


// Other includes
#include "Context/CContext.h"
#include "Reasoner/Ontology/CRole.h"


// Logger includes
#include "Logger/CLogger.h"


namespace Konclude {

	namespace Reasoner {

		using namespace Ontology;

		namespace Kernel {

			namespace Process {

				class CIndividualSaturationProcessNode;


				/*!
				 *
				 *		\class		CSaturationATMOSTMergingReservation
				 *		\author		Andreas Steigmiller
				 *		\version	0.1
				 *		\brief		Records the successor merges that the critical at-most tests of one saturation node rely on.
				 *
				 *		The critical test of an at-most restriction does not count a successor that represents the
				 *		qualification (for example the shared node of an existential restriction with the filler owl:Thing),
				 *		because it can be merged into any counted successor. If the counted successors already fill the
				 *		allowed number, that merge is necessary. A successor that is created over a role with several
				 *		restricted super roles is a successor for all of these restrictions, and each test alone would merge
				 *		it into one of its own successors, which together also merges these successors. The necessary merges
				 *		of a passed test are therefore committed as groups, and a later test of the same node must not merge
				 *		a member of a group with a successor outside of it. A successor is identified by its node and its
				 *		creation role, since a representative node stands for the successors of several existential
				 *		restrictions.
				 *
				 */
				class CSaturationATMOSTMergingReservation {
					// public methods
					public:
						//! Constructor
						CSaturationATMOSTMergingReservation(CContext* context);

						//! Forgets the merges of the previous test; the committed groups stay.
						CSaturationATMOSTMergingReservation* beginTestMergings();

						//! True if the merge would join a committed group with a successor outside of it.
						bool isMergingBlocked(CIndividualSaturationProcessNode* node1, CRole* creationRole1, CIndividualSaturationProcessNode* node2, CRole* creationRole2);

						//! Records a merge that the current test needs to get down to its cardinality.
						CSaturationATMOSTMergingReservation* addRequiredTestMerging(CIndividualSaturationProcessNode* node1, CRole* creationRole1, CIndividualSaturationProcessNode* node2, CRole* creationRole2);

						//! Commits the merges of the current test, which has passed.
						CSaturationATMOSTMergingReservation* commitTestMergings();


					// protected methods
					protected:
						typedef QPair<CIndividualSaturationProcessNode*,CRole*> CSuccessorKey;

						void joinGroups(const CSuccessorKey& key1, const CSuccessorKey& key2);

					// protected variables
					protected:
						CContext* mContext;
						cint64 mLastGroupId;
						// group id per committed successor, a missing entry means no group
						CPROCESSHASH<CSuccessorKey,cint64> mSuccessorGroupHash;
						// necessary merges of the current test
						CPROCESSLIST< QPair<CSuccessorKey,CSuccessorKey> > mTestMergingList;

					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_PROCESS_CSATURATIONATMOSTMERGINGRESERVATION_H
