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

#ifndef KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTIONBRANCHINGSTATISTICS_H
#define KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTIONBRANCHINGSTATISTICS_H

// Libraries includes
#include <atomic>


// Namespace includes
#include "OntologySettings.h"
#include "CBranchingStatistics.h"
#include "CDisjunctBranchingStatistics.h"


// Other includes


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Ontology {

			/*!
			 *
			 *		\class		CDisjunctionBranchingStatistics
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Learned record of a disjunction (an OR concept or an AND/EQ concept whose negation branches) and the list
			 *					of the learned records of its disjuncts, in the order of the operands
			 *
			 *		The record is shared by all nodes, tasks and worker threads of a reasoning session, therefore the counters are
			 *		atomic. It counts
			 *		- expanded: the branch points that were created for the disjunction (with at least two open disjuncts),
			 *		- clash partially involved: the alternatives that clashed while other alternatives of the branch point were still open,
			 *		- clash fully involved: the branch points whose alternatives all clashed,
			 *		- satisfiable occurrence: the branch points on the path from a found model to the root,
			 *		- cached model preference hits and misses, per task purpose: how often a disjunct that got the cached model bonus
			 *		  was on the path to a model (hit) or clashed (miss).
			 *		getBranchingDifficultyPriorityOffset() turns the clash counts into a processing priority offset (fail first: the
			 *		disjunctions whose alternatives tend to clash are branched first), getCachedModelPreferenceReliability() the hit
			 *		and miss counts into the weight of the cached model bonus.
			 *
			 */
			class CDisjunctionBranchingStatistics : public CBranchingStatistics {
				// public methods
				public:
					//! Constructor
					CDisjunctionBranchingStatistics();


					CDisjunctionBranchingStatistics* initDisjunctionBranchingStatistics();


					cint64 getExpandedCount();
					cint64 getClashFullyInvolvedCount();
					cint64 getClashPartiallyInvolvedCount();
					cint64 getSatisfiableOccurrenceCount();

					CDisjunctionBranchingStatistics* setExpandedCount(cint64 count);
					CDisjunctionBranchingStatistics* setClashFullyInvolvedCount(cint64 count);
					CDisjunctionBranchingStatistics* setClashPartiallyInvolvedCount(cint64 count);
					CDisjunctionBranchingStatistics* setSatisfiableOccurrenceCount(cint64 count);

					CDisjunctionBranchingStatistics* incExpandedCount(cint64 incCount = 1);
					CDisjunctionBranchingStatistics* incClashFullyInvolvedCount(cint64 incCount = 1);
					CDisjunctionBranchingStatistics* incClashPartiallyInvolvedCount(cint64 incCount = 1);
					CDisjunctionBranchingStatistics* incSatisfiableOccurrenceCount(cint64 incCount = 1);


					//! Hits and misses of the cached model preference for the task purpose (index from 0 to CACHEDMODELPREFERENCEPURPOSECOUNT - 1,
					//! other indexes are counted in the last slot)
					cint64 getCachedModelPreferenceHitCount(cint64 purpose);
					cint64 getCachedModelPreferenceMissCount(cint64 purpose);
					CDisjunctionBranchingStatistics* incCachedModelPreferenceHitCount(cint64 purpose, cint64 incCount = 1);
					CDisjunctionBranchingStatistics* incCachedModelPreferenceMissCount(cint64 purpose, cint64 incCount = 1);


					//! Processing priority offset in [0, 0.4] from the clashes per branch point, 0.4 * min(1, (partially + fully) / (expanded + 2)):
					//! an unused disjunction gets 0, a disjunction whose alternatives clash at every branch point approaches 0.4
					double getBranchingDifficultyPriorityOffset();
					static double getBranchingDifficultyPriorityOffset(cint64 expandedCount, cint64 clashPartiallyInvolvedCount, cint64 clashFullyInvolvedCount);

					//! Weight in (0, 1] of the cached model bonus for the task purpose, (hits + 4) / (hits + misses + 4): without evidence the
					//! cached model choice is trusted fully, every miss lowers the trust, every hit restores it
					double getCachedModelPreferenceReliability(cint64 purpose);
					static double getCachedModelPreferenceReliability(cint64 hitCount, cint64 missCount);


					CDisjunctBranchingStatistics* getDisjunctBranchingStatistics();
					CDisjunctionBranchingStatistics* addDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchingStatistics);
					CDisjunctionBranchingStatistics* setDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchingStatistics);


					static const cint64 CACHEDMODELPREFERENCEPURPOSECOUNT = 5;


				// protected methods
				protected:
					cint64 getCachedModelPreferenceSlot(cint64 purpose);

				// protected variables
				protected:

				// private methods
				private:

				// private variables
				private:

					CDisjunctBranchingStatistics* mDisjunctBranchingStatistics;

					std::atomic<cint64> mExpandedCount;
					std::atomic<cint64> mClashesFullyInvolvedCount;
					std::atomic<cint64> mClashesPartiallyInvolvedCount;
					std::atomic<cint64> mSatisfiableOccurrenceCount;

					std::atomic<cint64> mCachedModelPreferenceHitCount[CACHEDMODELPREFERENCEPURPOSECOUNT];
					std::atomic<cint64> mCachedModelPreferenceMissCount[CACHEDMODELPREFERENCEPURPOSECOUNT];

			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTIONBRANCHINGSTATISTICS_H
