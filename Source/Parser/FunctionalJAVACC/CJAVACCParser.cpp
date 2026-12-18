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

#include "CJAVACCParser.h"


namespace Konclude {

	namespace Parser {

		namespace FunctionalJAVACC {

			CJAVACCParser::CJAVACCParser() {
				mSkippedHasKeyAxiomCount = 0;
				mSkippedDLSafeRuleCount = 0;
			}


			cint64 CJAVACCParser::getSkippedHasKeyAxiomCount() const {
				return mSkippedHasKeyAxiomCount;
			}


			cint64 CJAVACCParser::getSkippedDLSafeRuleCount() const {
				return mSkippedDLSafeRuleCount;
			}


			CParseRuleAtom* CJAVACCParser::createObjectPropertyRuleAtom(COntologyBuilder* builder, CBuildExpression* property, const QString& variableName1, CBuildExpression* individual1, const QString& variableName2, CBuildExpression* individual2) {
				CParseRuleAtom* atom = nullptr;
				if (!individual1 && !individual2) {
					atom = new CParseRuleAtom(CParseRuleAtom::PROPERTYATOM);
					atom->mVariableName1 = variableName1;
					atom->mVariableName2 = variableName2;
					atom->mAtomExpression = property;
				} else if (!individual1) {
					// r(?x, b) holds iff ?x is an instance of ObjectHasValue(r b)
					atom = new CParseRuleAtom(CParseRuleAtom::CLASSATOM);
					atom->mVariableName1 = variableName1;
					atom->mAtomExpression = builder->getObjectHasValue(property, individual2);
				} else if (!individual2) {
					// r(a, ?y) holds iff ?y is an instance of ObjectHasValue(inverse(r) a)
					atom = new CParseRuleAtom(CParseRuleAtom::CLASSATOM);
					atom->mVariableName1 = variableName2;
					atom->mAtomExpression = builder->getObjectHasValue(builder->getInverseObjectPropertyOf(property), individual1);
				}
				return atom;
			}


			CParseRuleAtom* CJAVACCParser::createIndividualRelationRuleAtom(COntologyBuilder* builder, bool same, const QString& variableName1, CBuildExpression* individual1, const QString& variableName2, CBuildExpression* individual2) {
				CParseRuleAtom* atom = nullptr;
				if (!individual1 && !individual2) {
					atom = new CParseRuleAtom(same ? CParseRuleAtom::SAMEINDIVIDUALATOM : CParseRuleAtom::DIFFERENTINDIVIDUALSATOM);
					atom->mVariableName1 = variableName1;
					atom->mVariableName2 = variableName2;
				} else if (!individual1 || !individual2) {
					// ?x = a holds iff ?x is an instance of {a}, ?x != a iff ?x is an instance of the complement of {a}
					CEXPRESSIONLIST<CBuildExpression*> individualList;
					individualList.append(individual1 ? individual1 : individual2);
					CBuildExpression* nominal = builder->getObjectOneOf(individualList);
					atom = new CParseRuleAtom(CParseRuleAtom::CLASSATOM);
					atom->mVariableName1 = individual1 ? variableName2 : variableName1;
					atom->mAtomExpression = same ? nominal : builder->getObjectComplementOf(nominal);
				}
				return atom;
			}


			void CJAVACCParser::skipUnsupportedAxiom(UNSUPPORTEDAXIOMTYPE axiomType) {
				if (axiomType == UAT_HASKEY) {
					++mSkippedHasKeyAxiomCount;
				} else if (axiomType == UAT_DLSAFERULE) {
					++mSkippedDLSafeRuleCount;
				}
			}

		}; // end namespace FunctionalJAVACC

	}; // end namespace Parser

}; // end namespace Konclude
