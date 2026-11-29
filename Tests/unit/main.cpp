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
 * Runs all unit test suites of Tests/unit. Each suite lives in a directory of its own and is a function that
 * prints its checks and returns the number of failed ones.
 *
 * Build and run: cd Tests/unit && qmake unit-tests.pro && make -j && ./Release/KoncludeUnitTests
 * Exit code 0 = all checks passed, 1 = at least one failed.
 */

#include <iostream>

#include "KoncludeSettings.h"
#include "Utilities/UtilitiesSettings.h"


using namespace Konclude;
using namespace Konclude::Utilities;


cint64 runManagedContainerTests();
cint64 runBranchingStatisticsTests();


int main(int argc, char* argv[]) {
	cint64 failedCount = 0;
	failedCount += runManagedContainerTests();
	failedCount += runBranchingStatisticsTests();
	std::cout << "Unit tests: " << failedCount << " failed checks" << std::endl;
	return failedCount == 0 ? 0 : 1;
}
