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

#ifndef KONCLUDE_PARSER_FUNCTIONALJAVACC_CJAVACCPARSER_H
#define KONCLUDE_PARSER_FUNCTIONALJAVACC_CJAVACCPARSER_H


// Libraries includes
#include <QString>


// Namespace includes
#include "FunctionalJAVACCSettings.h"


// Other includes
#include "Parser/COntologyBuilder.h"
#include "Parser/CRuleExpressionCreator.h"
#include "Parser/CParseRuleAtom.h"


// Logger includes
#include "Logger/CLogger.h"

using namespace Konclude::Logger;



namespace Konclude {

	namespace Parser {

		using namespace Expression;

		namespace FunctionalJAVACC {


			/*! 
			 *
			 *		\class		CJAVACCParser
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		TODO
			 *
			 */
			class CJAVACCParser {
				// public methods
				public:
					//! Constructor
					CJAVACCParser();

					//! Axiom types that are parsed but not supported, i.e., they are skipped
					enum UNSUPPORTEDAXIOMTYPE { UAT_HASKEY, UAT_DLSAFERULE };

					//! Number of skipped HasKey axioms
					cint64 getSkippedHasKeyAxiomCount() const;

					//! Number of skipped DL-safe rules, i.e., rules with an atom that cannot be translated
					cint64 getSkippedDLSafeRuleCount() const;

				// protected methods
				protected:
					//! Records that a parsed axiom of the given type is not supported and skipped
					void skipUnsupportedAxiom(UNSUPPORTEDAXIOMTYPE axiomType);

					/*! Creates the atom for ObjectPropertyAtom(property arg1 arg2), where an argument is either a variable
					 *  (name, null individual) or an individual (empty name); an individual argument makes it a class atom
					 *  with ObjectHasValue on the other variable, nullptr if both arguments are individuals (not supported)
					 */
					CParseRuleAtom* createObjectPropertyRuleAtom(COntologyBuilder* builder, CBuildExpression* property, const QString& variableName1, CBuildExpression* individual1, const QString& variableName2, CBuildExpression* individual2);

					/*! Creates the atom for SameIndividualAtom (same) or DifferentIndividualsAtom (!same); an individual argument
					 *  makes it a class atom with the nominal of the individual (or its complement) on the other variable,
					 *  nullptr if both arguments are individuals (not supported)
					 */
					CParseRuleAtom* createIndividualRelationRuleAtom(COntologyBuilder* builder, bool same, const QString& variableName1, CBuildExpression* individual1, const QString& variableName2, CBuildExpression* individual2);

				// protected variables
				protected:
					cint64 mSkippedHasKeyAxiomCount;
					cint64 mSkippedDLSafeRuleCount;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace FunctionalJAVACC

	}; // end namespace Parser

}; // end namespace Konclude

#endif // KONCLUDE_PARSER_FUNCTIONALJAVACC_CJAVACCPARSER_H
