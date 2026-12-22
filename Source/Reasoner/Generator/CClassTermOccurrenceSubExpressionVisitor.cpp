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

#include "CClassTermOccurrenceSubExpressionVisitor.h"


namespace Konclude {

	namespace Reasoner {

		namespace Generator {


			CClassTermOccurrenceSubExpressionVisitor::CClassTermOccurrenceSubExpressionVisitor(CClassExpression* searchedClassExp) {
				mSearchedEntity = searchedClassExp;
				mFound = false;
			}


			bool CClassTermOccurrenceSubExpressionVisitor::occursIn(CBuildExpression* expression) {
				mFound = false;
				if (expression && mSearchedEntity) {
					expression->visitSubExpressions(this);
				}
				return mFound;
			}


			bool CClassTermOccurrenceSubExpressionVisitor::visitSubExpression(CBuildExpression* expression, CBuildExpression* subExpression, CSubExpressionVisitor* visitor) {
				if (!mFound && subExpression) {
					subExpression->visitSubExpressions(this);
				}
				return true;
			}


			bool CClassTermOccurrenceSubExpressionVisitor::visitEntity(CBuildExpression* expression, CExpressionEntity* entity, CSubExpressionVisitor* visitor) {
				if (entity == mSearchedEntity) {
					mFound = true;
				}
				return true;
			}


		}; // end namespace Generator

	}; // end namespace Reasoner

}; // end namespace Konclude
