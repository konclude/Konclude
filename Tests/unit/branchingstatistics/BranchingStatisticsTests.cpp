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

/*
 * Unit tests of the learned branching statistics of the disjuncts (CDisjunctBranchingStatistics).
 *
 * The tableau algorithm gives every branch of a disjunction a priority, and the higher priority is tried
 * first:
 *
 *     priority = depth + 1 + cached model bonus (0.3 if the cached consistency model contains the added
 *                disjunct, 0.2 otherwise) + learned offset + position offset
 *
 * The learned offset comes from a record per disjunct (how often it was expanded, involved in a clash,
 * on the path to a model) that is shared by all tests and worker threads of a reasoning session. The
 * checks pin down the properties the order depends on:
 *
 * - smoothing: an unused disjunct is neutral, a single lucky try does not outrank a long record (the old
 *   rate sat/expanded gave 1 of 1 the full bonus, and a single forced choice of one subsumption test then
 *   flipped the branch order of every later test);
 * - the learned offset stays in [-0.1, 0.1], also for counters that a concurrent reader sees out of step;
 * - the position offset keeps the operand order, stays above -0.01 and does not depend on the counters
 *   (the old offset was -n/(10k) for an unused disjunct and -n/(100000k) after its first use, so the first
 *   use alone moved a disjunct by up to 0.1);
 * - the counters are atomic: increments from several threads are not lost.
 *
 * The record of a disjunction (CDisjunctionBranchingStatistics) adds two learned parts:
 *
 * - the difficulty offset of the disjunction order: a disjunction waits at priority 1.5 in the concept queue of a node, and
 *   the ones whose alternatives tended to clash get up to 0.4 more, so that they are branched first (fail first), but never
 *   reach the at-most rule (3);
 * - the reliability of the cached model bonus, per task purpose: the 0.1 bonus for the disjunct that the cached consistency
 *   model chose is multiplied with (hits + 4) / (hits + misses + 4), so that a choice that keeps clashing in, e.g., the
 *   classification tests loses its bonus there without losing it in the consistency check.
 *
 * The choose rule of a qualified at-most restriction (CQualifyBranchingStatistics) keeps one such record for each of its two
 * alternatives; the negated qualification gets 0.1 more, so it stays first unless the records clearly differ.
 *
 * Part of Tests/unit (unit-tests.pro); main.cpp runs this suite with runBranchingStatisticsTests(), which returns
 * the number of failed checks.
 */

#include <QString>
#include <cmath>
#include <iostream>
#include <thread>
#include <vector>

#include "Reasoner/Ontology/CDisjunctBranchingStatistics.h"
#include "Reasoner/Ontology/CDisjunctionBranchingStatistics.h"
#include "Reasoner/Ontology/CQualifyBranchingStatistics.h"


using namespace Konclude;
using namespace Konclude::Reasoner::Ontology;


namespace {

	cint64 sCheckCount = 0;
	cint64 sFailureCount = 0;

	void check(bool passed, const QString& description) {
		++sCheckCount;
		if (!passed) {
			++sFailureCount;
			std::cout << "FAILED CHECK: " << description.toStdString() << std::endl;
		}
	}


	// a record as the reasoner builds it: every model path and every clash also counts as an expansion
	CDisjunctBranchingStatistics* createRecord(cint64 satisfiableCount, cint64 clashCount) {
		CDisjunctBranchingStatistics* stats = new CDisjunctBranchingStatistics();
		stats->initDisjunctBranchingStatistics(nullptr);
		stats->incExpandedCount(satisfiableCount + clashCount);
		stats->incSatisfiableOccurrenceCount(satisfiableCount);
		stats->incClashInvolvedCount(clashCount);
		return stats;
	}


	// the part of the priority that the statistics decide (depth and the constant 1 are equal for all branches of a disjunction)
	double branchPriority(bool cachedModelContainsDisjunct, CDisjunctBranchingStatistics* stats, cint64 branchNumber, cint64 branchCount) {
		double cachedModelBonus = cachedModelContainsDisjunct ? 0.3 : 0.2;
		return cachedModelBonus + stats->getLearnedPriorityOffset() + CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(branchNumber, branchCount);
	}


	void testUnusedDisjunctIsNeutral() {
		CDisjunctBranchingStatistics* unused = createRecord(0, 0);
		check(unused->getLearnedPriorityOffset() == 0., QString("smoothing: a disjunct without record has learned offset 0, got %1").arg(unused->getLearnedPriorityOffset()));
		check(CDisjunctBranchingStatistics::getLearnedPriorityOffset(10, 0, 0) == 0., QString("smoothing: expansions without clash and model are neutral"));
		CDisjunctBranchingStatistics* balanced = createRecord(5, 5);
		check(balanced->getLearnedPriorityOffset() == 0., QString("smoothing: as many models as clashes are neutral, got %1").arg(balanced->getLearnedPriorityOffset()));
		delete unused;
		delete balanced;
	}


	void testDirectionAndMonotonicity() {
		double previous = -1.;
		for (cint64 sat = 0; sat <= 20; ++sat) {
			double offset = CDisjunctBranchingStatistics::getLearnedPriorityOffset(sat + 3, 3, sat);
			check(offset > previous, QString("monotonicity: one more model (%1 models, 3 clashes) raises the offset").arg(sat));
			previous = offset;
		}
		previous = 1.;
		for (cint64 clash = 0; clash <= 20; ++clash) {
			double offset = CDisjunctBranchingStatistics::getLearnedPriorityOffset(clash + 3, clash, 3);
			check(offset < previous, QString("monotonicity: one more clash (3 models, %1 clashes) lowers the offset").arg(clash));
			previous = offset;
		}
		check(CDisjunctBranchingStatistics::getLearnedPriorityOffset(1, 0, 1) > 0., QString("direction: a model raises the priority"));
		check(CDisjunctBranchingStatistics::getLearnedPriorityOffset(1, 1, 0) < 0., QString("direction: a clash lowers the priority"));
	}


	void testSingleTryDoesNotOutrankLongRecord() {
		// the measured records of the time.owl case: the first disjunct was on 56 model paths and in 1 clash, the second one
		// was tried once, in a test whose test node forced the choice, and led to a model
		CDisjunctBranchingStatistics* longRecord = createRecord(56, 1);
		CDisjunctBranchingStatistics* singleTry = createRecord(1, 0);
		check(longRecord->getLearnedPriorityOffset() > singleTry->getLearnedPriorityOffset(),
			QString("smoothing: 56 models and 1 clash (%1) outrank 1 model in 1 try (%2)").arg(longRecord->getLearnedPriorityOffset()).arg(singleTry->getLearnedPriorityOffset()));
		check(branchPriority(false, longRecord, 1, 2) > branchPriority(false, singleTry, 2, 2),
			QString("order: the first disjunct with the long record stays first when the cached model contains neither"));
		check(branchPriority(true, longRecord, 1, 2) > branchPriority(false, singleTry, 2, 2),
			QString("order: the first disjunct stays first when the cached model contains it"));
		check(branchPriority(false, longRecord, 1, 2) < branchPriority(true, singleTry, 2, 2),
			QString("order: the cached model bonus still decides for a disjunct with a short good record"));
		check(singleTry->getLearnedPriorityOffset() <= 0.04, QString("smoothing: one model in one try gives at most 0.04, got %1").arg(singleTry->getLearnedPriorityOffset()));
		delete longRecord;
		delete singleTry;
	}


	void testLongRecordsConverge() {
		// with many samples the smoothed offset approaches the plain rate difference divided by 10
		double offset = CDisjunctBranchingStatistics::getLearnedPriorityOffset(100000, 0, 100000);
		check(std::fabs(offset - 0.1) < 0.0001, QString("convergence: only models give almost 0.1, got %1").arg(offset));
		offset = CDisjunctBranchingStatistics::getLearnedPriorityOffset(100000, 100000, 0);
		check(std::fabs(offset + 0.1) < 0.0001, QString("convergence: only clashes give almost -0.1, got %1").arg(offset));
		offset = CDisjunctBranchingStatistics::getLearnedPriorityOffset(100000, 25000, 75000);
		check(std::fabs(offset - 0.05) < 0.0001, QString("convergence: 75%% models and 25%% clashes give almost 0.05, got %1").arg(offset));
	}


	void testBounds() {
		cint64 values[] = { 0, 1, 2, 3, 10, 1000, 1000000 };
		for (cint64 expanded : values) {
			for (cint64 clash : values) {
				for (cint64 sat : values) {
					// also counts that a reader sees out of step (clash or satisfiable count ahead of the expanded count)
					double offset = CDisjunctBranchingStatistics::getLearnedPriorityOffset(expanded, clash, sat);
					check(offset >= -0.1 && offset <= 0.1 && !std::isnan(offset),
						QString("bounds: offset %1 for expanded %2, clash %3, satisfiable %4 is in [-0.1, 0.1]").arg(offset).arg(expanded).arg(clash).arg(sat));
				}
			}
		}
	}


	void testPositionOffset() {
		for (cint64 branchCount = 1; branchCount <= 8; ++branchCount) {
			double previous = 1.;
			for (cint64 branchNumber = 1; branchNumber <= branchCount; ++branchNumber) {
				double offset = CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(branchNumber, branchCount);
				check(offset < previous, QString("position: disjunct %1 of %2 comes after disjunct %3").arg(branchNumber).arg(branchCount).arg(branchNumber - 1));
				check(offset > -0.01 && offset <= 0., QString("position: offset %1 of disjunct %2 of %3 is in (-0.01, 0]").arg(offset).arg(branchNumber).arg(branchCount));
				previous = offset;
			}
		}
		check(CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(1, 0) == 0., QString("position: no operands give 0"));
	}


	void testFirstUseDoesNotJump() {
		// the priority change of the second of two disjuncts after its first successful use is the learned part only; the old
		// formula added 0.1 for the success and another 0.1 because the position offset shrank from -0.05 to almost 0
		CDisjunctBranchingStatistics* before = createRecord(0, 0);
		CDisjunctBranchingStatistics* after = createRecord(1, 0);
		double change = branchPriority(false, after, 2, 2) - branchPriority(false, before, 2, 2);
		check(std::fabs(change - after->getLearnedPriorityOffset()) < 1e-12, QString("first use: the position offset does not change, the priority changes by the learned offset only"));
		check(change < 0.05, QString("first use: one successful use raises the priority by less than 0.05, got %1").arg(change));
		CDisjunctBranchingStatistics* clashed = createRecord(0, 1);
		check(branchPriority(false, clashed, 1, 2) < branchPriority(false, before, 2, 2),
			QString("first use: a first disjunct whose only try clashed goes behind an unused second one"));
		delete before;
		delete after;
		delete clashed;
	}


	void testConcurrentIncrements() {
		CDisjunctBranchingStatistics* shared = createRecord(0, 0);
		const cint64 threadCount = 4;
		const cint64 incrementCount = 200000;
		std::vector<std::thread> threads;
		for (cint64 i = 0; i < threadCount; ++i) {
			threads.push_back(std::thread([shared, incrementCount]() {
				for (cint64 j = 0; j < incrementCount; ++j) {
					shared->incExpandedCount();
					shared->incSatisfiableOccurrenceCount();
					shared->incClashInvolvedCount(2);
				}
			}));
		}
		for (std::thread& thread : threads) {
			thread.join();
		}
		check(shared->getExpandedCount() == threadCount * incrementCount, QString("atomic: %1 expansions counted, expected %2").arg(shared->getExpandedCount()).arg(threadCount * incrementCount));
		check(shared->getSatisfiableOccurrenceCount() == threadCount * incrementCount, QString("atomic: %1 models counted, expected %2").arg(shared->getSatisfiableOccurrenceCount()).arg(threadCount * incrementCount));
		check(shared->getClashInvolvedCount() == 2 * threadCount * incrementCount, QString("atomic: %1 clashes counted, expected %2").arg(shared->getClashInvolvedCount()).arg(2 * threadCount * incrementCount));
		delete shared;
	}


	void testDisjunctionDifficulty() {
		check(CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(0, 0, 0) == 0., QString("difficulty: an unused disjunction gets 0"));
		check(CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(50, 0, 0) == 0., QString("difficulty: a disjunction whose first alternative always works gets 0"));
		double previous = -1.;
		for (cint64 clashes = 0; clashes <= 40; ++clashes) {
			double offset = CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(40, clashes, 0);
			check(offset > previous, QString("difficulty: one more clash (%1 of 40 branch points) raises the offset").arg(clashes));
			previous = offset;
		}
		check(CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(1, 1, 0) < 0.15,
			QString("difficulty: one clash at one branch point gives at most 0.15, got %1").arg(CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(1, 1, 0)));
		check(std::fabs(CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(100000, 100000, 100000) - 0.4) < 1e-12,
			QString("difficulty: clashing at every branch point gives the maximum 0.4"));
		cint64 values[] = { -1, 0, 1, 2, 10, 1000000 };
		for (cint64 expanded : values) {
			for (cint64 partially : values) {
				for (cint64 fully : values) {
					double offset = CDisjunctionBranchingStatistics::getBranchingDifficultyPriorityOffset(expanded, partially, fully);
					check(offset >= 0. && offset <= 0.4 && !std::isnan(offset),
						QString("difficulty: offset %1 for expanded %2, partially %3, fully %4 is in [0, 0.4]").arg(offset).arg(expanded).arg(partially).arg(fully));
					// a disjunction waits at 1.5 in the concept queue, the at-most rule has 3: the learned offset must not reach it
					check(1.5 + offset < 3., QString("difficulty: the disjunction stays below the at-most rule"));
				}
			}
		}
		CDisjunctionBranchingStatistics* hard = new CDisjunctionBranchingStatistics();
		CDisjunctionBranchingStatistics* easy = new CDisjunctionBranchingStatistics();
		hard->incExpandedCount(20)->incClashPartiallyInvolvedCount(15)->incClashFullyInvolvedCount(3)->incSatisfiableOccurrenceCount(2);
		easy->incExpandedCount(20)->incSatisfiableOccurrenceCount(20);
		check(hard->getBranchingDifficultyPriorityOffset() > easy->getBranchingDifficultyPriorityOffset(), QString("difficulty: a disjunction whose alternatives clash is branched before one whose first alternative works"));
		delete hard;
		delete easy;
	}


	void testCachedModelPreferenceReliability() {
		check(CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(0, 0) == 1., QString("reliability: without evidence the cached model choice is trusted fully"));
		check(CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(100, 0) == 1., QString("reliability: only hits keep the full trust"));
		double previous = 2.;
		for (cint64 misses = 0; misses <= 30; ++misses) {
			double reliability = CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(0, misses);
			check(reliability < previous && reliability > 0., QString("reliability: one more miss (%1) lowers the trust and keeps it positive").arg(misses));
			previous = reliability;
		}
		check(CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(0, 1) >= 0.8, QString("reliability: a single miss costs at most a fifth of the bonus"));
		check(CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(20, 4) > CDisjunctionBranchingStatistics::getCachedModelPreferenceReliability(0, 4),
			QString("reliability: hits restore the trust"));

		CDisjunctionBranchingStatistics* stats = new CDisjunctionBranchingStatistics();
		const cint64 consistencyPurpose = 0;
		const cint64 classificationPurpose = 1;
		stats->incCachedModelPreferenceMissCount(classificationPurpose, 40);
		stats->incCachedModelPreferenceHitCount(consistencyPurpose, 40);
		check(stats->getCachedModelPreferenceReliability(consistencyPurpose) == 1., QString("reliability: misses in classification tests do not lower the trust in consistency checks"));
		check(stats->getCachedModelPreferenceReliability(classificationPurpose) < 0.1,
			QString("reliability: 40 misses in classification tests lower the trust there to below 0.1, got %1").arg(stats->getCachedModelPreferenceReliability(classificationPurpose)));
		stats->incCachedModelPreferenceMissCount(-3)->incCachedModelPreferenceMissCount(1000);
		check(stats->getCachedModelPreferenceMissCount(CDisjunctionBranchingStatistics::CACHEDMODELPREFERENCEPURPOSECOUNT - 1) == 2,
			QString("reliability: purposes outside the range are counted in the last slot"));

		// the time.owl shape: the cached model preferred the disjunct that keeps failing in the tests; once the misses are learned,
		// the long record of the other disjunct outweighs the bonus
		CDisjunctBranchingStatistics* goodRecord = createRecord(40, 0);
		CDisjunctBranchingStatistics* cachedRecord = createRecord(0, 0);
		double cachedBonus = 0.2 + 0.1 * stats->getCachedModelPreferenceReliability(classificationPurpose);
		double cachedPriority = cachedBonus + cachedRecord->getLearnedPriorityOffset() + CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(1, 2);
		double otherPriority = 0.2 + goodRecord->getLearnedPriorityOffset() + CDisjunctBranchingStatistics::getBranchPositionPriorityOffset(2, 2);
		check(otherPriority > cachedPriority, QString("reliability: after the misses a good record beats an unreliable cached model choice"));
		check(0.3 + cachedRecord->getLearnedPriorityOffset() > 0.2 + createRecord(1, 0)->getLearnedPriorityOffset(),
			QString("reliability: without misses the cached model choice still beats a single lucky try"));
		delete goodRecord;
		delete cachedRecord;
		delete stats;
	}


	void testDisjunctionConcurrentIncrements() {
		CDisjunctionBranchingStatistics* shared = new CDisjunctionBranchingStatistics();
		const cint64 threadCount = 4;
		const cint64 incrementCount = 100000;
		std::vector<std::thread> threads;
		for (cint64 i = 0; i < threadCount; ++i) {
			threads.push_back(std::thread([shared, incrementCount, i]() {
				for (cint64 j = 0; j < incrementCount; ++j) {
					shared->incExpandedCount()->incClashPartiallyInvolvedCount()->incClashFullyInvolvedCount()->incSatisfiableOccurrenceCount();
					shared->incCachedModelPreferenceHitCount(i % 2)->incCachedModelPreferenceMissCount(i % 2);
				}
			}));
		}
		for (std::thread& thread : threads) {
			thread.join();
		}
		cint64 expected = threadCount * incrementCount;
		check(shared->getExpandedCount() == expected && shared->getClashPartiallyInvolvedCount() == expected && shared->getClashFullyInvolvedCount() == expected && shared->getSatisfiableOccurrenceCount() == expected,
			QString("atomic: the disjunction counters lose no update (%1, %2, %3, %4 of %5)").arg(shared->getExpandedCount()).arg(shared->getClashPartiallyInvolvedCount()).arg(shared->getClashFullyInvolvedCount()).arg(shared->getSatisfiableOccurrenceCount()).arg(expected));
		check(shared->getCachedModelPreferenceHitCount(0) + shared->getCachedModelPreferenceHitCount(1) == expected && shared->getCachedModelPreferenceMissCount(0) + shared->getCachedModelPreferenceMissCount(1) == expected,
			QString("atomic: the cached model preference counters lose no update"));
		shared->initDisjunctionBranchingStatistics();
		check(shared->getExpandedCount() == 0 && shared->getCachedModelPreferenceHitCount(0) == 0 && shared->getDisjunctBranchingStatistics() == nullptr, QString("init: the disjunction record is reset"));
		delete shared;
	}


	// the part of the priority of a choose rule branch that the statistics decide: the negated qualification gets 0.1 more
	double qualifyBranchPriority(bool negated, CDisjunctBranchingStatistics* stats) {
		return (negated ? 0.1 : 0.) + stats->getLearnedPriorityOffset();
	}


	void testQualifyRecords() {
		CQualifyBranchingStatistics* stats = new CQualifyBranchingStatistics();
		stats->initQualifyBranchingStatistics(nullptr);
		CDisjunctBranchingStatistics* negatedStats = stats->getQualificationBranchingStatistics(true);
		CDisjunctBranchingStatistics* positiveStats = stats->getQualificationBranchingStatistics(false);
		check(negatedStats != positiveStats, QString("qualify: the two alternatives have their own records"));
		check(stats->getQualificationBranchingStatistics(true) == negatedStats, QString("qualify: an alternative always gets the same record"));
		check(qualifyBranchPriority(true, negatedStats) > qualifyBranchPriority(false, positiveStats), QString("qualify: without records the negated qualification is tried first"));

		negatedStats->incExpandedCount()->incClashInvolvedCount();
		check(qualifyBranchPriority(true, negatedStats) > qualifyBranchPriority(false, positiveStats), QString("qualify: a single clash of the negated qualification does not change the order"));

		negatedStats->incExpandedCount(40)->incClashInvolvedCount(40);
		positiveStats->incExpandedCount(40)->incSatisfiableOccurrenceCount(40);
		check(qualifyBranchPriority(true, negatedStats) < qualifyBranchPriority(false, positiveStats), QString("qualify: a negated qualification that keeps clashing goes behind a qualification that leads to models"));
		check(positiveStats->getClashInvolvedCount() == 0 && negatedStats->getSatisfiableOccurrenceCount() == 0, QString("qualify: the counts of one alternative do not reach the other one"));

		stats->initQualifyBranchingStatistics(nullptr);
		check(negatedStats->getExpandedCount() == 0 && positiveStats->getExpandedCount() == 0, QString("qualify: init resets both records"));
		delete stats;
	}


	void testInitResets() {
		CDisjunctBranchingStatistics* stats = createRecord(3, 4);
		stats->initDisjunctBranchingStatistics(nullptr);
		check(stats->getExpandedCount() == 0 && stats->getClashInvolvedCount() == 0 && stats->getSatisfiableOccurrenceCount() == 0, QString("init: the counters are reset"));
		stats->setExpandedCount(7)->setClashInvolvedCount(2)->setSatisfiableOccurrenceCount(5);
		check(stats->getExpandedCount() == 7 && stats->getClashInvolvedCount() == 2 && stats->getSatisfiableOccurrenceCount() == 5, QString("set: the counters take the given values"));
		delete stats;
	}

}


cint64 runBranchingStatisticsTests() {
	std::cout << "Branching statistics tests" << std::endl;

	testUnusedDisjunctIsNeutral();
	testDirectionAndMonotonicity();
	testSingleTryDoesNotOutrankLongRecord();
	testLongRecordsConverge();
	testBounds();
	testPositionOffset();
	testFirstUseDoesNotJump();
	testConcurrentIncrements();
	testDisjunctionDifficulty();
	testCachedModelPreferenceReliability();
	testDisjunctionConcurrentIncrements();
	testQualifyRecords();
	testInitResets();

	std::cout << "Branching statistics tests: " << sCheckCount << " checks, " << sFailureCount << " failed" << std::endl;
	return sFailureCount;
}
