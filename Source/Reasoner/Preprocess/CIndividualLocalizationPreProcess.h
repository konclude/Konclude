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

#ifndef KONCLUDE_REASONER_PREPROCESS_CINDIVIDUALLOCALIZATIONPREPROCESS_H
#define KONCLUDE_REASONER_PREPROCESS_CINDIVIDUALLOCALIZATIONPREPROCESS_H

// Libraries includes


// Namespace includes
#include "CConcreteOntologyPreProcess.h"
#include "CConceptRoleIndividualLocator.h"


// Other includes
#include "Utilities/CHashableIntConvertedNTuble.hpp"
#include "Utilities/CMemoryManager.hpp"
#include "Utilities/CDynamicExpandingMemoryManager.hpp"


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Preprocess {

			/*! 
			 *
			 *		\class		CIndividualLocalizationPreProcess
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Gives every ontology version its own individuals. The processing data of an individual (saturation, computed
			 *					consequences) belongs to one version, i.e. an individual must not be shared with the previous version.
			 *
			 */
			class CIndividualLocalizationPreProcess : public CConcreteOntologyPreProcess {
				// public methods
				public:
					//! Constructor
					CIndividualLocalizationPreProcess();

					//! Destructor
					virtual ~CIndividualLocalizationPreProcess();

					virtual CConcreteOntology* preprocess(CConcreteOntology* ontology, CPreProcessContext* context);


				// protected methods
				protected:
					void localizeIndividual(CIndividual* individual, CIndividualVector* indiVec, CConcreteOntology* ontology);
					//! Lets the role assertions refer to the individuals of this ontology version.
					void updateRoleAssertions(CIndividual* individual, CIndividualVector* indiVec);

				// protected variables
				protected:

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Preprocess

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_PREPROCESS_CINDIVIDUALLOCALIZATIONPREPROCESS_H
