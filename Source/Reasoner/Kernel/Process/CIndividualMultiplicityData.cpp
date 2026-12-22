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

#include "CIndividualMultiplicityData.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Process {


				CIndividualMultiplicityData::CIndividualMultiplicityData() {
					mExplicitSuccessors = false;
					clearMultiplicityData();
				}


				CIndividualMultiplicityData* CIndividualMultiplicityData::initMultiplicityData(cint64 multiplicity, CConcept* originConcept, bool originConceptNegated) {
					mMultiplicity = multiplicity;
					mOriginConcept = originConcept;
					mOriginConceptNegated = originConceptNegated;
					mMergedPieces = false;
					mVariableMultiplicity = false;
					return this;
				}


				CIndividualMultiplicityData* CIndividualMultiplicityData::clearMultiplicityData() {
					mMultiplicity = 0;
					mOriginConcept = nullptr;
					mOriginConceptNegated = false;
					mMergedPieces = false;
					mVariableMultiplicity = false;
					return this;
				}


				cint64 CIndividualMultiplicityData::getMultiplicity() {
					return mMultiplicity;
				}


				bool CIndividualMultiplicityData::hasMultiplicity() {
					return mMultiplicity > 1 || (mVariableMultiplicity && mMultiplicity > 0);
				}


				CIndividualMultiplicityData* CIndividualMultiplicityData::setMultiplicity(cint64 multiplicity) {
					mMultiplicity = multiplicity;
					return this;
				}


				bool CIndividualMultiplicityData::isVariableMultiplicity() {
					return mVariableMultiplicity;
				}


				CIndividualMultiplicityData* CIndividualMultiplicityData::setVariableMultiplicity(bool variable) {
					mVariableMultiplicity = variable;
					return this;
				}


				CConcept* CIndividualMultiplicityData::getOriginConcept() {
					return mOriginConcept;
				}


				bool CIndividualMultiplicityData::isOriginConceptNegated() {
					return mOriginConceptNegated;
				}


				bool CIndividualMultiplicityData::hasMergedPieces() {
					return mMergedPieces;
				}


				CIndividualMultiplicityData* CIndividualMultiplicityData::setMergedPieces(bool mergedPieces) {
					mMergedPieces = mergedPieces;
					return this;
				}


				bool CIndividualMultiplicityData::hasExplicitSuccessors() {
					return mExplicitSuccessors;
				}


				CIndividualMultiplicityData* CIndividualMultiplicityData::setExplicitSuccessors(bool explicitSuccessors) {
					mExplicitSuccessors = explicitSuccessors;
					return this;
				}


			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
