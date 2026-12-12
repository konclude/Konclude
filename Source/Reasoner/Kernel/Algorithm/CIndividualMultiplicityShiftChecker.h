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

#ifndef KONCLUDE_REASONER_KERNEL_ALGORITHM_CINDIVIDUALMULTIPLICITYSHIFTCHECKER_H
#define KONCLUDE_REASONER_KERNEL_ALGORITHM_CINDIVIDUALMULTIPLICITYSHIFTCHECKER_H

// Libraries includes
#include <QVector>

// Namespace includes
#include "AlgorithmSettings.h"

// Other includes


// Logger includes
#include "Logger/CLogger.h"



namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Algorithm {

				/*!
				 *
				 *		\class		CIndividualMultiplicityShiftChecker
				 *		\author		Andreas Steigmiller
				 *		\version	0.1
				 *		\brief		Decides whether the numbers of individuals of multiplicity nodes can be chosen such that the number restrictions hold
				 *
				 *		The variables are the numbers of individuals of the multiplicity nodes of one node, each of them at least 1, and the
				 *		constraints are the number restrictions of that node, i.e., sums of variables (with coefficients 1) that must be at
				 *		least or at most a bound. The checker first tests the current values (the witnesses) and otherwise searches integer
				 *		values by branch and bound over an exact rational linear relaxation. The result is never "feasible" without an integer
				 *		solution that was verified; if the search exceeds its limits or the numbers become too large, the result is undecided.
				 *
				 */
				class CIndividualMultiplicityShiftChecker {
					// public methods
					public:
						enum CHECKRESULT { FEASIBLE, INFEASIBLE, UNDECIDED };

						//! Constructor
						CIndividualMultiplicityShiftChecker();

						CIndividualMultiplicityShiftChecker* clear();

						//! Adds a variable with the lower bound 1 and its current value, returns its index
						cint64 addVariable(cint64 witness);
						CIndividualMultiplicityShiftChecker* addAtLeastConstraint(const QVector<cint64>& variables, cint64 bound);
						CIndividualMultiplicityShiftChecker* addAtMostConstraint(const QVector<cint64>& variables, cint64 bound);

						CHECKRESULT check();

						cint64 getVariableCount();
						cint64 getWitness(cint64 variable);
						cint64 getSearchNodeCount();

					// protected methods
					protected:
						class CRational {
							public:
								cint64 mNumerator;
								cint64 mDenominator;
						};

						class CConstraint {
							public:
								QVector<cint64> mVariables;
								cint64 mBound;
								bool mAtLeast;
						};

						bool isSatisfied(const QVector<cint64>& values);
						CHECKRESULT solveLinearRelaxation(const QVector<cint64>& lowerBounds, const QVector<cint64>& upperBounds, QVector<CRational>& values);

						bool safeMultiply(cint64 a, cint64 b, cint64& result);
						bool safeAdd(cint64 a, cint64 b, cint64& result);
						bool makeRational(cint64 numerator, cint64 denominator, CRational& result);
						bool addRational(const CRational& a, const CRational& b, CRational& result);
						bool subtractRational(const CRational& a, const CRational& b, CRational& result);
						bool multiplyRational(const CRational& a, const CRational& b, CRational& result);
						bool divideRational(const CRational& a, const CRational& b, CRational& result);
						cint64 floorRational(const CRational& a);

					// protected variables
					protected:
						QVector<cint64> mWitnesses;
						QVector<CConstraint> mConstraints;
						cint64 mSearchNodeCount;
						cint64 mSearchNodeLimit;

					// private methods
					private:

					// private variables
					private:

				};

			}; // end namespace Algorithm

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude

#endif // KONCLUDE_REASONER_KERNEL_ALGORITHM_CINDIVIDUALMULTIPLICITYSHIFTCHECKER_H
