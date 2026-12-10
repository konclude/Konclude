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

#include "CIndividualMultiplicityGroupData.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Process {


				CIndividualMultiplicityGroupData::CIndividualMultiplicityGroupData() {
					initMultiplicityGroupData(nullptr,nullptr,false,0,nullptr,nullptr);
				}


				CIndividualMultiplicityGroupData* CIndividualMultiplicityGroupData::initMultiplicityGroupData(CConceptDescriptor* conceptDescriptor, CDependencyTrackPoint* depTrackPoint, bool atLeast, cint64 bound, CIndividualLinkEdge* lastLink, CIndividualMultiplicityGroupData* next) {
					mConceptDescriptor = conceptDescriptor;
					mDependencyTrackPoint = depTrackPoint;
					mAtLeast = atLeast;
					mBound = bound;
					mLastLink = lastLink;
					mNext = next;
					return this;
				}


				CConceptDescriptor* CIndividualMultiplicityGroupData::getConceptDescriptor() {
					return mConceptDescriptor;
				}


				CDependencyTrackPoint* CIndividualMultiplicityGroupData::getDependencyTrackPoint() {
					return mDependencyTrackPoint;
				}


				bool CIndividualMultiplicityGroupData::isAtLeastGroup() {
					return mAtLeast;
				}


				cint64 CIndividualMultiplicityGroupData::getBound() {
					return mBound;
				}


				CIndividualLinkEdge* CIndividualMultiplicityGroupData::getLastLink() {
					return mLastLink;
				}


				CIndividualMultiplicityGroupData* CIndividualMultiplicityGroupData::getNext() {
					return mNext;
				}


			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
