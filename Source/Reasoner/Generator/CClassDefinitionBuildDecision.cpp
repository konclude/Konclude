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

#include "CClassDefinitionBuildDecision.h"


namespace Konclude {

	namespace Reasoner {

		namespace Generator {


			CClassDefinitionBuildDecision::CClassDefinitionBuildDecision() {
				mLazyDefinitionBody = nullptr;
			}


			CClassDefinitionBuildDecision* CClassDefinitionBuildDecision::addSkippedAxiom(CClassAxiomExpression* axiomExp) {
				mSkippedAxiomSet.insert(axiomExp);
				return this;
			}


			bool CClassDefinitionBuildDecision::isAxiomSkipped(CClassAxiomExpression* axiomExp) const {
				return mSkippedAxiomSet.contains(axiomExp);
			}


			CClassDefinitionBuildDecision* CClassDefinitionBuildDecision::setLazyDefinitionBody(CClassTermExpression* bodyExp) {
				mLazyDefinitionBody = bodyExp;
				return this;
			}


			CClassTermExpression* CClassDefinitionBuildDecision::getLazyDefinitionBody() const {
				return mLazyDefinitionBody;
			}


			CClassDefinitionBuildDecision* CClassDefinitionBuildDecision::addRedirectedDefinitionBody(CClassTermExpression* bodyExp) {
				mRedirectedDefinitionBodySet.insert(bodyExp);
				return this;
			}


			bool CClassDefinitionBuildDecision::isDefinitionBodyRedirected(CClassTermExpression* bodyExp) const {
				return mRedirectedDefinitionBodySet.contains(bodyExp);
			}


		}; // end namespace Generator

	}; // end namespace Reasoner

}; // end namespace Konclude
