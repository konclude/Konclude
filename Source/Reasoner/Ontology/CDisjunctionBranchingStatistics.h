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
			 *		\brief		Branching data of a disjunction (an OR concept or an AND/EQ concept whose negation branches): the list of
			 *					the learned records of its disjuncts, in the order of the operands
			 *
			 */
			class CDisjunctionBranchingStatistics : public CBranchingStatistics {
				// public methods
				public:
					//! Constructor
					CDisjunctionBranchingStatistics();

 
					CDisjunctionBranchingStatistics* initDisjunctionBranchingStatistics();


CDisjunctBranchingStatistics* getDisjunctBranchingStatistics();
					CDisjunctionBranchingStatistics* addDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchingStatistics);
					CDisjunctionBranchingStatistics* setDisjunctBranchingStatistics(CDisjunctBranchingStatistics* disjunctBranchingStatistics);

				// protected methods
				protected:

				// protected variables
				protected:

				// private methods
				private:

				// private variables
				private:

					CDisjunctBranchingStatistics* mDisjunctBranchingStatistics;


			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_ONTOLOGY_CDISJUNCTIONBRANCHINGSTATISTICS_H
