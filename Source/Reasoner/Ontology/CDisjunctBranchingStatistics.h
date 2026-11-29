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

#ifndef KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTBRANCHINGSTATISTICS_H
#define KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTBRANCHINGSTATISTICS_H

// Libraries includes
#include <atomic>

// Namespace includes
#include "OntologySettings.h"
#include "CBranchingStatistics.h"


// Other includes
#include "Utilities/Container/CLinker.h"
#include "Utilities/CSortedNegLinker.hpp"


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	using namespace Utilities::Container;

	namespace Reasoner {

		namespace Ontology {

			/*! 
			 *
			 *		\class		CDisjunctBranchingStatistics
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Learned record of one disjunct of a disjunction: how often it was chosen, how often an
			 *					alternative with it clashed and how often it was on the path to a model
			 *
			 *		The record is shared by all nodes, tasks and worker threads of a reasoning session, therefore the
			 *		counters are atomic. getLearnedPriorityOffset() turns the record into the learned part of a branch
			 *		priority, getBranchPositionPriorityOffset() gives the fixed part that keeps the operand order for
			 *		disjuncts with equal records.
			 *
			 */
			class CDisjunctBranchingStatistics : public CBranchingStatistics, public CLinkerBase< CSortedNegLinker<CConcept*>*,CDisjunctBranchingStatistics > {
				// public methods
				public:
					//! Constructor
					CDisjunctBranchingStatistics();


					CDisjunctBranchingStatistics* initDisjunctBranchingStatistics(CSortedNegLinker<CConcept*>* disjunctLinker);

					CSortedNegLinker<CConcept*>* getDisjunctLinker();

					cint64 getExpandedCount();
					cint64 getClashInvolvedCount();
					cint64 getSatisfiableOccurrenceCount();


					CDisjunctBranchingStatistics* setExpandedCount(cint64 count);
					CDisjunctBranchingStatistics* setClashInvolvedCount(cint64 count);
					CDisjunctBranchingStatistics* setSatisfiableOccurrenceCount(cint64 count);


					CDisjunctBranchingStatistics* incExpandedCount(cint64 incCount = 1);
					CDisjunctBranchingStatistics* incClashInvolvedCount(cint64 incCount = 1);
					CDisjunctBranchingStatistics* incSatisfiableOccurrenceCount(cint64 incCount = 1);


					//! Learned priority offset in [-0.1, 0.1], the difference of the Laplace smoothed satisfiable and clash rates divided by 10,
					//! i.e., (satisfiable - clash) / (10 * (expanded + 2)): an unused disjunct gets 0 and a few lucky tries count little
					double getLearnedPriorityOffset();

					//! Learned priority offset for the given counts, see getLearnedPriorityOffset()
					static double getLearnedPriorityOffset(cint64 expandedCount, cint64 clashInvolvedCount, cint64 satisfiableOccurrenceCount);

					//! Fixed priority offset of the branchNumber-th (counted from 1) of branchCount disjuncts, in (-0.01, 0) and independent of the
					//! counters, so that the first use of a disjunct does not change its priority by itself
					static double getBranchPositionPriorityOffset(cint64 branchNumber, cint64 branchCount);


				// protected methods
				protected:

				// protected variables
				protected:

				// private methods
				private:

				// private variables
				private:

					std::atomic<cint64> mExpandedCount;
					std::atomic<cint64> mClashesInvolvedCount;
					std::atomic<cint64> mSatisfiableOccurrenceCount;


			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTBRANCHINGSTATISTICS_H
