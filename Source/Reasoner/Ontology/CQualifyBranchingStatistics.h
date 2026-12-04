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

#ifndef KONCLUDE_REASONER_ONTOLOGY_CQUALIFYBRANCHINGSTATISTICS_H
#define KONCLUDE_REASONER_ONTOLOGY_CQUALIFYBRANCHINGSTATISTICS_H

// Libraries includes


// Namespace includes
#include "OntologySettings.h"
#include "CBranchingStatistics.h"
#include "CDisjunctBranchingStatistics.h"


// Other includes
#include "Utilities/CSortedNegLinker.hpp"


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Ontology {

			/*! 
			 *
			 *		\class		CQualifyBranchingStatistics
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Learned records of the two alternatives of the choose (qualify) rule of one at-most restriction
			 *
			 *		The choose rule adds either the negated qualification or the qualification to a neighbour of a node with
			 *		a qualified at-most restriction. Each alternative has one record with the same meaning and the same
			 *		learned priority offset as the record of a disjunct (CDisjunctBranchingStatistics): how often the
			 *		alternative was chosen, how often it clashed and how often it was on the path to a model. The records are
			 *		shared by all nodes, tasks and worker threads of a reasoning session.
			 *
			 */
			class CQualifyBranchingStatistics : public CBranchingStatistics {
				// public methods
				public:
					//! Constructor
					CQualifyBranchingStatistics();

					CQualifyBranchingStatistics* initQualifyBranchingStatistics(CSortedNegLinker<CConcept*>* qualificationLinker);

					//! The record of the alternative that adds the negated qualification (negated = true) or the qualification
					CDisjunctBranchingStatistics* getQualificationBranchingStatistics(bool negated);

				// protected methods
				protected:

				// protected variables
				protected:

				// private methods
				private:

				// private variables
				private:
					CDisjunctBranchingStatistics mNegatedQualificationStats;
					CDisjunctBranchingStatistics mPositiveQualificationStats;

			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_ONTOLOGY_CQUALIFYBRANCHINGSTATISTICS_H
