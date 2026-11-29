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

#include "CORDisjunctDependencyTrackPoint.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Process {

				namespace Dependency {


					CORDisjunctDependencyTrackPoint::CORDisjunctDependencyTrackPoint(CDependencyNode* depNode) : CNonDeterministicDependencyTrackPoint(depNode) {
						mDisjunctConceptLinker = nullptr;
						mDisjunctBranchStats = nullptr;
						mCachedModelPreferred = false;
					}


					CSortedNegLinker<CConcept*>* CORDisjunctDependencyTrackPoint::getDisjunctConceptLinker() {
						return mDisjunctConceptLinker;
					}

					CDisjunctBranchingStatistics* CORDisjunctDependencyTrackPoint::getDisjunctBranchingStatistics() {
						return mDisjunctBranchStats;
					}


					CORDisjunctDependencyTrackPoint* CORDisjunctDependencyTrackPoint::setDisjunctConceptLinker(CSortedNegLinker<CConcept*>* disjunctConLinker) {
						mDisjunctConceptLinker = disjunctConLinker;
						return this;
					}

					CORDisjunctDependencyTrackPoint* CORDisjunctDependencyTrackPoint::setDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchStats) {
						mDisjunctBranchStats = disjunctBranchStats;
						return this;
					}

					bool CORDisjunctDependencyTrackPoint::isCachedModelPreferred() {
						return mCachedModelPreferred;
					}

					CORDisjunctDependencyTrackPoint* CORDisjunctDependencyTrackPoint::setCachedModelPreferred(bool cachedModelPreferred) {
						mCachedModelPreferred = cachedModelPreferred;
						return this;
					}



				}; // end namespace Dependency

			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
