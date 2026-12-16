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

#ifndef KONCLUDE_REASONER_GENERATOR_CCLASSDEFINITIONBUILDDECISION_H
#define KONCLUDE_REASONER_GENERATOR_CCLASSDEFINITIONBUILDDECISION_H


// Libraries includes
#include <QSet>

// Namespace includes


// Other includes
#include "Parser/Expressions/CClassAxiomExpression.h"
#include "Parser/Expressions/CClassTermExpression.h"

// Logger includes
#include "Logger/CLogger.h"





namespace Konclude {

	using namespace Parser::Expression;

	namespace Reasoner {

		namespace Generator {

			/*! 
			 *
			 *		\class		CClassDefinitionBuildDecision
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		How the ontology builder builds the axioms of one named class with definitions
			 *
			 *		A definition EquivalentClasses(A C) stays a lazily unfolded CCEQ concept only while A has no other
			 *		axiom with A on the left. The decision lists the axioms of A that are skipped because they are
			 *		redundant (SubClassOf(A owl:Thing), SubClassOf(A C) or SubClassOf(A D) for a conjunct D of C), and,
			 *		for a class with several definitions A = C1, A = C2, ..., the first body C1 that stays lazy and the
			 *		further definitions that are built as C1 = C2, ... instead (the same models, but A has one definition).
			 *
			 */
			class CClassDefinitionBuildDecision {
				// public methods
				public:
					//! Constructor
					CClassDefinitionBuildDecision();

					CClassDefinitionBuildDecision* addSkippedAxiom(CClassAxiomExpression* axiomExp);
					bool isAxiomSkipped(CClassAxiomExpression* axiomExp) const;

					CClassDefinitionBuildDecision* setLazyDefinitionBody(CClassTermExpression* bodyExp);
					CClassTermExpression* getLazyDefinitionBody() const;

					//! A further definition body C2 that is built as equivalence to the lazy body C1
					CClassDefinitionBuildDecision* addRedirectedDefinitionBody(CClassTermExpression* bodyExp);
					bool isDefinitionBodyRedirected(CClassTermExpression* bodyExp) const;

				// protected methods
				protected:

				// protected variables
				protected:
					QSet<CClassAxiomExpression*> mSkippedAxiomSet;
					QSet<CClassTermExpression*> mRedirectedDefinitionBodySet;
					CClassTermExpression* mLazyDefinitionBody;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Generator

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // end KONCLUDE_REASONER_GENERATOR_CCLASSDEFINITIONBUILDDECISION_H
