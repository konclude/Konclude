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

#ifndef KONCLUDE_REASONER_KERNEL_PROCESS_DEPENDENCY_CQUALIFYCHOICEDEPENDENCYTRACKPOINT_H
#define KONCLUDE_REASONER_KERNEL_PROCESS_DEPENDENCY_CQUALIFYCHOICEDEPENDENCYTRACKPOINT_H

// Libraries includes


// Namespace includes
#include "DependencySettings.h"
#include "CNonDeterministicDependencyTrackPoint.h"


// Other includes
#include "Reasoner/Ontology/CDisjunctBranchingStatistics.h"

// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		using namespace Ontology;

		namespace Kernel {

			namespace Process {

				namespace Dependency {

					/*! 
					 *
					 *		\class		CQUALIFYChoiceDependencyTrackPoint
					 *		\author		Andreas Steigmiller
					 *		\version	0.1
					 *		\brief		Branch of the choose (qualify) rule, i.e., one of the two alternatives that add the negated qualification or the qualification to a neighbour
					 *
					 *		The branch keeps the learned record of its alternative, so that a clash of the branch and a model on
					 *		its path can be counted for that alternative without knowing the at-most restriction.
					 *
					 */
					class CQUALIFYChoiceDependencyTrackPoint : public CNonDeterministicDependencyTrackPoint {
						// public methods
						public:
							//! Constructor
							CQUALIFYChoiceDependencyTrackPoint(CDependencyNode* depNode = nullptr);

							//! The learned record of the alternative of this branch, nullptr if the at-most restriction has none
							CDisjunctBranchingStatistics* getQualificationBranchingStatistics();
							CQUALIFYChoiceDependencyTrackPoint* setQualificationBranchingStatistics(CDisjunctBranchingStatistics* qualificationBranchStats);

						// protected methods
						protected:

						// protected variables
						protected:
							CDisjunctBranchingStatistics* mQualificationBranchStats;

						// private methods
						private:

						// private variables
						private:


					};

				}; // end namespace Dependency

			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_PROCESS_DEPENDENCY_CQUALIFYCHOICEDEPENDENCYTRACKPOINT_H
