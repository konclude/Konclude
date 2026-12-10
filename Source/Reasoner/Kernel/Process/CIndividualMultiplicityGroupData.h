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

#ifndef KONCLUDE_REASONER_KERNEL_PROCESS_CINDIVIDUALMULTIPLICITYGROUPDATA_H
#define KONCLUDE_REASONER_KERNEL_PROCESS_CINDIVIDUALMULTIPLICITYGROUPDATA_H

// Libraries includes


// Namespace includes
#include "ProcessSettings.h"
#include "CConceptDescriptor.h"
#include "Reasoner/Kernel/Process/Dependency/CDependencyTrackPoint.h"
#include "CIndividualLinkEdge.h"

// Other includes


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Process {

				using namespace Dependency;

				/*!
				 *
				 *		\class		CIndividualMultiplicityGroupData
				 *		uthor		Andreas Steigmiller
				 *		ersion	0.1
				 *		rief		A number restriction of a node that constrains the numbers of individuals of its multiplicity neighbours
				 *
				 *		The groups of a node are the at-least restrictions that created multiplicity neighbours and the at-most restrictions
				 *		whose application is completed while multiplicity neighbours are counted. The multiplicity shift check of the node
				 *		chooses the numbers of individuals of the variable multiplicity neighbours such that every group holds. The members of
				 *		a group are found again in the links of the node: the neighbours over the role of the restriction that have its
				 *		qualification, for an at-most restriction only those linked up to the last link that its application handled, since
				 *		newer neighbours are candidates of a further application. The groups of a node form a list, the newest first, and a
				 *		newer group of the same restriction replaces an older one.
				 *
				 */
				class CIndividualMultiplicityGroupData {
					// public methods
					public:
						//! Constructor
						CIndividualMultiplicityGroupData();

						CIndividualMultiplicityGroupData* initMultiplicityGroupData(CConceptDescriptor* conceptDescriptor, CDependencyTrackPoint* depTrackPoint, bool atLeast, cint64 bound, CIndividualLinkEdge* lastLink, CIndividualMultiplicityGroupData* next);

						CConceptDescriptor* getConceptDescriptor();
						CDependencyTrackPoint* getDependencyTrackPoint();
						bool isAtLeastGroup();
						cint64 getBound();
						CIndividualLinkEdge* getLastLink();
						CIndividualMultiplicityGroupData* getNext();

					// protected methods
					protected:

					// protected variables
					protected:
						CConceptDescriptor* mConceptDescriptor;
						CDependencyTrackPoint* mDependencyTrackPoint;
						bool mAtLeast;
						cint64 mBound;
						CIndividualLinkEdge* mLastLink;
						CIndividualMultiplicityGroupData* mNext;

					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_PROCESS_CINDIVIDUALMULTIPLICITYGROUPDATA_H
