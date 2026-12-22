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

#ifndef KONCLUDE_REASONER_GENERATOR_CCLASSTERMOCCURRENCESUBEXPRESSIONVISITOR_H
#define KONCLUDE_REASONER_GENERATOR_CCLASSTERMOCCURRENCESUBEXPRESSIONVISITOR_H


// Libraries includes


// Namespace includes


// Other includes
#include "Parser/Expressions/CBuildExpression.h"
#include "Parser/Expressions/CSubExpressionVisitor.h"
#include "Parser/Expressions/CExpressionEntity.h"
#include "Parser/Expressions/CClassExpression.h"

// Logger includes
#include "Logger/CLogger.h"





namespace Konclude {

	using namespace Parser::Expression;

	namespace Reasoner {

		namespace Generator {

			/*! 
			 *
			 *		\class		CClassTermOccurrenceSubExpressionVisitor
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Tests whether a named class occurs somewhere in a class expression
			 *
			 *		Used by the ontology builder to keep cyclic definitions such as A = not(A) out of the rules that keep a
			 *		definition lazily unfolded: such definitions must not become more often lazy than before.
			 *
			 */
			class CClassTermOccurrenceSubExpressionVisitor : public CSubExpressionVisitor {
				// public methods
				public:
					//! Constructor
					CClassTermOccurrenceSubExpressionVisitor(CClassExpression* searchedClassExp);

					//! Returns true if the searched class occurs in the expression (or is the expression)
					bool occursIn(CBuildExpression* expression);

					virtual bool visitSubExpression(CBuildExpression* expression, CBuildExpression* subExpression, CSubExpressionVisitor* visitor);
					virtual bool visitEntity(CBuildExpression* expression, CExpressionEntity* entity, CSubExpressionVisitor* visitor);

				// protected methods
				protected:

				// protected variables
				protected:
					CExpressionEntity* mSearchedEntity;
					bool mFound;

				// private methods
				private:

				// private variables
				private:

			};

		}; // end namespace Generator

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // end KONCLUDE_REASONER_GENERATOR_CCLASSTERMOCCURRENCESUBEXPRESSIONVISITOR_H
