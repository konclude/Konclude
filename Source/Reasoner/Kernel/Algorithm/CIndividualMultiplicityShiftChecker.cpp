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

#include "CIndividualMultiplicityShiftChecker.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Algorithm {

				// the magnitude of all numbers in the computation stays below this limit, i.e., products of two of them cannot overflow
				// the check and a larger number makes the result undecided
				static const cint64 MULTIPLICITY_SHIFT_NUMBER_LIMIT = Q_INT64_C(0x3FFFFFFFFFFFFFFF);


				CIndividualMultiplicityShiftChecker::CIndividualMultiplicityShiftChecker() {
					mSearchNodeLimit = 2000;
					clear();
				}


				CIndividualMultiplicityShiftChecker* CIndividualMultiplicityShiftChecker::clear() {
					mWitnesses.clear();
					mConstraints.clear();
					mSearchNodeCount = 0;
					return this;
				}


				cint64 CIndividualMultiplicityShiftChecker::addVariable(cint64 witness) {
					mWitnesses.append(qMax<cint64>(1,witness));
					return mWitnesses.size()-1;
				}


				CIndividualMultiplicityShiftChecker* CIndividualMultiplicityShiftChecker::addAtLeastConstraint(const QVector<cint64>& variables, cint64 bound) {
					CConstraint constraint;
					constraint.mVariables = variables;
					constraint.mBound = bound;
					constraint.mAtLeast = true;
					mConstraints.append(constraint);
					return this;
				}


				CIndividualMultiplicityShiftChecker* CIndividualMultiplicityShiftChecker::addAtMostConstraint(const QVector<cint64>& variables, cint64 bound) {
					CConstraint constraint;
					constraint.mVariables = variables;
					constraint.mBound = bound;
					constraint.mAtLeast = false;
					mConstraints.append(constraint);
					return this;
				}


				cint64 CIndividualMultiplicityShiftChecker::getVariableCount() {
					return mWitnesses.size();
				}


				cint64 CIndividualMultiplicityShiftChecker::getWitness(cint64 variable) {
					return mWitnesses[variable];
				}


				cint64 CIndividualMultiplicityShiftChecker::getSearchNodeCount() {
					return mSearchNodeCount;
				}


				bool CIndividualMultiplicityShiftChecker::isSatisfied(const QVector<cint64>& values) {
					for (const CConstraint& constraint : mConstraints) {
						cint64 sum = 0;
						for (cint64 variable : constraint.mVariables) {
							if (!safeAdd(sum,values[variable],sum)) {
								return false;
							}
						}
						if ((constraint.mAtLeast && sum < constraint.mBound) || (!constraint.mAtLeast && sum > constraint.mBound)) {
							return false;
						}
					}
					return true;
				}


				CIndividualMultiplicityShiftChecker::CHECKRESULT CIndividualMultiplicityShiftChecker::check() {
					mSearchNodeCount = 0;
					if (isSatisfied(mWitnesses)) {
						return FEASIBLE;
					}
					cint64 variableCount = mWitnesses.size();
					// depth-first branch and bound, the open nodes are pairs of lower and upper bounds (an upper bound of -1 is no bound)
					QVector< QVector<cint64> > openLowerBounds;
					QVector< QVector<cint64> > openUpperBounds;
					openLowerBounds.append(QVector<cint64>(variableCount,1));
					openUpperBounds.append(QVector<cint64>(variableCount,-1));
					while (!openLowerBounds.isEmpty()) {
						QVector<cint64> lowerBounds = openLowerBounds.takeLast();
						QVector<cint64> upperBounds = openUpperBounds.takeLast();
						if (++mSearchNodeCount > mSearchNodeLimit) {
							return UNDECIDED;
						}
						QVector<CRational> values;
						CHECKRESULT relaxationResult = solveLinearRelaxation(lowerBounds,upperBounds,values);
						if (relaxationResult == UNDECIDED) {
							return UNDECIDED;
						} else if (relaxationResult == INFEASIBLE) {
							continue;
						}
						cint64 fractionalVariable = -1;
						for (cint64 i = 0; i < variableCount && fractionalVariable < 0; ++i) {
							if (values[i].mDenominator != 1) {
								fractionalVariable = i;
							}
						}
						if (fractionalVariable < 0) {
							QVector<cint64> integerValues(variableCount);
							for (cint64 i = 0; i < variableCount; ++i) {
								integerValues[i] = values[i].mNumerator;
							}
							if (!isSatisfied(integerValues)) {
								return UNDECIDED;
							}
							mWitnesses = integerValues;
							return FEASIBLE;
						}
						cint64 floorValue = floorRational(values[fractionalVariable]);
						QVector<cint64> upperLowerBounds = lowerBounds;
						upperLowerBounds[fractionalVariable] = floorValue+1;
						openLowerBounds.append(upperLowerBounds);
						openUpperBounds.append(upperBounds);
						if (floorValue >= lowerBounds[fractionalVariable]) {
							QVector<cint64> lowerUpperBounds = upperBounds;
							lowerUpperBounds[fractionalVariable] = floorValue;
							openLowerBounds.append(lowerBounds);
							openUpperBounds.append(lowerUpperBounds);
						}
					}
					return INFEASIBLE;
				}


				CIndividualMultiplicityShiftChecker::CHECKRESULT CIndividualMultiplicityShiftChecker::solveLinearRelaxation(const QVector<cint64>& lowerBounds, const QVector<cint64>& upperBounds, QVector<CRational>& values) {
					// Phase one of the simplex method with exact rational numbers and Bland's rule: the variables are shifted by their lower
					// bounds (y = x - lower bound >= 0), every constraint and every upper bound is a row with a slack (at-most) or a surplus
					// (at-least) variable and an artificial variable, whose sum is minimized; the relaxation is feasible if it reaches 0. The
					// artificial variables never enter the basis again, i.e., their columns are not stored.
					cint64 variableCount = lowerBounds.size();
					QVector< QVector<cint64> > rowCoefficients;
					QVector<cint64> rowBounds;
					QVector<bool> rowAtLeast;
					for (const CConstraint& constraint : mConstraints) {
						QVector<cint64> coefficients(variableCount,0);
						cint64 bound = constraint.mBound;
						for (cint64 variable : constraint.mVariables) {
							coefficients[variable] += 1;
							if (!safeAdd(bound,-lowerBounds[variable],bound)) {
								return UNDECIDED;
							}
						}
						rowCoefficients.append(coefficients);
						rowBounds.append(bound);
						rowAtLeast.append(constraint.mAtLeast);
					}
					for (cint64 i = 0; i < variableCount; ++i) {
						if (upperBounds[i] >= 0) {
							if (upperBounds[i] < lowerBounds[i]) {
								return INFEASIBLE;
							}
							QVector<cint64> coefficients(variableCount,0);
							coefficients[i] = 1;
							rowCoefficients.append(coefficients);
							rowBounds.append(upperBounds[i]-lowerBounds[i]);
							rowAtLeast.append(false);
						}
					}

					cint64 rowCount = rowCoefficients.size();
					cint64 columnCount = variableCount+rowCount;
					CRational zero;
					zero.mNumerator = 0;
					zero.mDenominator = 1;
					QVector< QVector<CRational> > tableau(rowCount,QVector<CRational>(columnCount+1,zero));
					QVector<cint64> basis(rowCount,-1);
					for (cint64 r = 0; r < rowCount; ++r) {
						cint64 sign = rowBounds[r] < 0 ? -1 : 1;
						for (cint64 j = 0; j < variableCount; ++j) {
							tableau[r][j].mNumerator = sign*rowCoefficients[r][j];
						}
						tableau[r][variableCount+r].mNumerator = sign*(rowAtLeast[r] ? -1 : 1);
						tableau[r][columnCount].mNumerator = sign*rowBounds[r];
					}
					QVector<CRational> reducedCosts(columnCount+1,zero);
					for (cint64 r = 0; r < rowCount; ++r) {
						for (cint64 j = 0; j <= columnCount; ++j) {
							if (!addRational(reducedCosts[j],tableau[r][j],reducedCosts[j])) {
								return UNDECIDED;
							}
						}
					}

					cint64 iterationLimit = 50*(columnCount+1)*(rowCount+1);
					for (cint64 iteration = 0; ; ++iteration) {
						if (iteration > iterationLimit) {
							return UNDECIDED;
						}
						cint64 entering = -1;
						for (cint64 j = 0; j < columnCount && entering < 0; ++j) {
							if (reducedCosts[j].mNumerator > 0) {
								entering = j;
							}
						}
						if (entering < 0) {
							break;
						}
						cint64 leaving = -1;
						CRational minRatio;
						for (cint64 r = 0; r < rowCount; ++r) {
							if (tableau[r][entering].mNumerator > 0) {
								CRational ratio;
								if (!divideRational(tableau[r][columnCount],tableau[r][entering],ratio)) {
									return UNDECIDED;
								}
								cint64 comparison = -1;
								if (leaving >= 0) {
									CRational difference;
									if (!subtractRational(ratio,minRatio,difference)) {
										return UNDECIDED;
									}
									comparison = difference.mNumerator < 0 ? -1 : (difference.mNumerator > 0 ? 1 : 0);
								}
								// ties go to the row with the smallest basic variable, artificial ones (-1) first
								if (comparison < 0 || (comparison == 0 && basis[r] < basis[leaving])) {
									leaving = r;
									minRatio = ratio;
								}
							}
						}
						if (leaving < 0) {
							// cannot happen in phase one, the artificial sum is bounded below by 0
							return UNDECIDED;
						}
						CRational pivot = tableau[leaving][entering];
						for (cint64 j = 0; j <= columnCount; ++j) {
							if (!divideRational(tableau[leaving][j],pivot,tableau[leaving][j])) {
								return UNDECIDED;
							}
						}
						for (cint64 r = 0; r <= rowCount; ++r) {
							QVector<CRational>& row = r < rowCount ? tableau[r] : reducedCosts;
							if (r == leaving || row[entering].mNumerator == 0) {
								continue;
							}
							CRational factor = row[entering];
							for (cint64 j = 0; j <= columnCount; ++j) {
								CRational product;
								if (!multiplyRational(factor,tableau[leaving][j],product) || !subtractRational(row[j],product,row[j])) {
									return UNDECIDED;
								}
							}
						}
						basis[leaving] = entering;
					}

					if (reducedCosts[columnCount].mNumerator != 0) {
						return INFEASIBLE;
					}
					values = QVector<CRational>(variableCount);
					for (cint64 i = 0; i < variableCount; ++i) {
						values[i].mNumerator = lowerBounds[i];
						values[i].mDenominator = 1;
					}
					for (cint64 r = 0; r < rowCount; ++r) {
						if (basis[r] >= 0 && basis[r] < variableCount) {
							if (!addRational(values[basis[r]],tableau[r][columnCount],values[basis[r]])) {
								return UNDECIDED;
							}
						}
					}
					return FEASIBLE;
				}


				bool CIndividualMultiplicityShiftChecker::safeMultiply(cint64 a, cint64 b, cint64& result) {
					if (a == 0 || b == 0) {
						result = 0;
						return true;
					}
					cint64 absA = a < 0 ? -a : a;
					cint64 absB = b < 0 ? -b : b;
					if (absA > MULTIPLICITY_SHIFT_NUMBER_LIMIT || absB > MULTIPLICITY_SHIFT_NUMBER_LIMIT || absA > MULTIPLICITY_SHIFT_NUMBER_LIMIT / absB) {
						return false;
					}
					result = a*b;
					return true;
				}


				bool CIndividualMultiplicityShiftChecker::safeAdd(cint64 a, cint64 b, cint64& result) {
					cint64 absA = a < 0 ? -a : a;
					cint64 absB = b < 0 ? -b : b;
					if (absA > MULTIPLICITY_SHIFT_NUMBER_LIMIT / 2 || absB > MULTIPLICITY_SHIFT_NUMBER_LIMIT / 2) {
						return false;
					}
					result = a+b;
					return true;
				}


				bool CIndividualMultiplicityShiftChecker::makeRational(cint64 numerator, cint64 denominator, CRational& result) {
					if (denominator == 0) {
						return false;
					}
					if (denominator < 0) {
						numerator = -numerator;
						denominator = -denominator;
					}
					cint64 a = numerator < 0 ? -numerator : numerator;
					cint64 b = denominator;
					while (b != 0) {
						cint64 t = a % b;
						a = b;
						b = t;
					}
					if (a > 1) {
						numerator /= a;
						denominator /= a;
					}
					result.mNumerator = numerator;
					result.mDenominator = denominator;
					return true;
				}


				bool CIndividualMultiplicityShiftChecker::addRational(const CRational& a, const CRational& b, CRational& result) {
					cint64 n1 = 0, n2 = 0, n = 0, d = 0;
					if (!safeMultiply(a.mNumerator,b.mDenominator,n1) || !safeMultiply(b.mNumerator,a.mDenominator,n2) || !safeAdd(n1,n2,n) || !safeMultiply(a.mDenominator,b.mDenominator,d)) {
						return false;
					}
					return makeRational(n,d,result);
				}


				bool CIndividualMultiplicityShiftChecker::subtractRational(const CRational& a, const CRational& b, CRational& result) {
					CRational negatedB;
					negatedB.mNumerator = -b.mNumerator;
					negatedB.mDenominator = b.mDenominator;
					return addRational(a,negatedB,result);
				}


				bool CIndividualMultiplicityShiftChecker::multiplyRational(const CRational& a, const CRational& b, CRational& result) {
					cint64 n = 0, d = 0;
					if (!safeMultiply(a.mNumerator,b.mNumerator,n) || !safeMultiply(a.mDenominator,b.mDenominator,d)) {
						return false;
					}
					return makeRational(n,d,result);
				}


				bool CIndividualMultiplicityShiftChecker::divideRational(const CRational& a, const CRational& b, CRational& result) {
					if (b.mNumerator == 0) {
						return false;
					}
					cint64 n = 0, d = 0;
					if (!safeMultiply(a.mNumerator,b.mDenominator,n) || !safeMultiply(a.mDenominator,b.mNumerator,d)) {
						return false;
					}
					return makeRational(n,d,result);
				}


				cint64 CIndividualMultiplicityShiftChecker::floorRational(const CRational& a) {
					cint64 quotient = a.mNumerator / a.mDenominator;
					if (a.mNumerator < 0 && quotient * a.mDenominator != a.mNumerator) {
						--quotient;
					}
					return quotient;
				}


			}; // end namespace Algorithm

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
