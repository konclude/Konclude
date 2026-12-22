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

#ifndef KONCLUDE_REASONER_CONSISTENCE_CCONSISTENCE_H
#define KONCLUDE_REASONER_CONSISTENCE_CCONSISTENCE_H

// Libraries includes


// Namespace includes
#include "ConsistenceSettings.h"
#include "CConsistenceData.h"
#include "CConsistenceStatistics.h"

// Other includes


// Logger includes
#include "Logger/CLogger.h"


namespace Konclude {

	namespace Reasoner {

		namespace Consistence {

			/*! 
			 *
			 *		\class		CConsistence
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		TODO
			 *
			 */
			class CConsistence {
				// public methods
				public:
					//! Whether the consistency of the ontology has been decided, and how.
					enum CONSISTENCYSTATE { CSUNDECIDED, CSCONSISTENT, CSINCONSISTENT };

					//! Constructor
					CConsistence();

					//! Destructor
					virtual ~CConsistence();


					//! True only if the consistency was decided and the ontology is consistent.
					bool isOntologyConsistent();
					//! True only if the consistency was decided and the ontology is inconsistent.
					bool isOntologyInconsistent();
					//! False as long as no consistency test has finished, e.g., after a failed (out of memory) computation.
					bool isOntologyConsistencyDecided();
					CONSISTENCYSTATE getConsistencyState();
					CConsistence* setOntologyConsistent(bool consistency);

					CConsistenceData* getConsistenceModelData();
					bool hasConsistenceModelData();
					CConsistence* setConsistenceModelData(CConsistenceData* consData);


					//! True if the completion graphs of the consistency data contain all individuals, i.e. if a later ontology version can continue them.
					bool isCompletionGraphComplete();
					CConsistence* setCompletionGraphComplete(bool complete);

					bool areIndividualsRepresentativelyStored();
					bool areAllIndividualsRepresentativelyStored();

					CConsistence* setIndividualsRepresentativelyStored(bool representativelyStored);
					CConsistence* setAllIndividualsRepresentativelyStored(bool representativelyStored);

					bool hasConsistenceStatistics();

					CConsistenceStatistics* getConsistenceStatistics();

					CConsistence* setConsistenceStatistics(CConsistenceStatistics* statColl);


				// protected methods
				protected:

				// protected variables
				protected:
					CONSISTENCYSTATE mConsistencyState;
					CConsistenceData* mConsData;
					bool mRepresentativelyStored;
					bool mAllRepresentativelyStored;
					bool mCompletionGraphComplete;

					CConsistenceStatistics* mStatsColl;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Consistence

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_CONSISTENCE_CCONSISTENCE_H
