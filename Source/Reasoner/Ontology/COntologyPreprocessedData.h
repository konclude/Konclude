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

#ifndef KONCLUDE_REASONER_ONTOLOGY_CONTOLOGYPREPROCESSEDDATA_H
#define KONCLUDE_REASONER_ONTOLOGY_CONTOLOGYPREPROCESSEDDATA_H

// Libraries includes


// Namespace includes
#include "OntologySettings.h"
#include "COntologyContext.h"
#include "COntologyDataBoxes.h"
#include "COntologyStringMapping.h"
#include "COntologyStructureSummary.h"
#include "COntologyBuildData.h"
#include "COntologyIncrementalRevisionData.h"


// Other includes


// Logger includes
#include "Logger/CLogger.h"


namespace Konclude {

	namespace Reasoner {

		namespace Ontology {

			/*! 
			 *
			 *		\class		COntologyPreprocessedData
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		The finished preprocessing data of one ontology version, i.e. everything from which the next version can continue.
			 *					It is created once after the last preprocessing step and never changed afterwards. It has its own containers,
			 *					i.e. the version itself can detach or extend its containers while another thread copies from this object.
			 *
			 */
			class COntologyPreprocessedData {
				// public methods
				public:
					//! Constructor
					COntologyPreprocessedData(CBoxContext* boxContext, COntologyDataBoxes* dataBoxes, COntologyStringMapping* stringMapping, COntologyStructureSummary* structureSummary,
							COntologyBuildData* buildData, COntologyIncrementalRevisionData* incRevData);

					COntologyDataBoxes* getDataBoxes();
					COntologyStringMapping* getStringMapping();
					COntologyStructureSummary* getStructureSummary();
					const CBUILDSET<CDeclarationAxiomExpression*>& getDeclarationAxiomSet();

					COntologyIncrementalAxiomChangeData* getCummulativeAxiomChangeData();
					cint64 getLastChangeCountedAxiom();

				// protected methods
				protected:

				// protected variables
				protected:
					COntologyDataBoxes mDataBoxes;
					COntologyStringMapping mStringMapping;
					COntologyStructureSummary mStructureSummary;
					CBUILDSET<CDeclarationAxiomExpression*> mDeclarationAxiomSet;

					COntologyIncrementalAxiomChangeData mCummulativeAxiomChangeData;
					cint64 mLastChangeCountedAxiom;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_ONTOLOGY_CONTOLOGYPREPROCESSEDDATA_H
