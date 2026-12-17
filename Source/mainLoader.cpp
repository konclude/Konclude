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

#ifndef KONCLUDE_COMPILE_JNI_INTERFACE



#include <QCoreApplication>

#include "CKoncludeInfo.h"

#include "Concurrent/CConcurrentTaskScheduler.h"

#include "Utilities/UtilitiesSettings.h"
#include "Utilities/Memory/CSystemAllocatorTuning.h"

#include "Logger/CLogger.h"
#include "Logger/CConsolePrintLogObserver.h"
#include "Logger/CQtDebugPrintLogObserver.h"


#include "Control/Loader/CCommandLineLoader.h"
#include "Control/Loader/CDefaultLoaderFactory.h"

#include "Control/Interface/CommandLine/CCommandLinePreparationTranslatorSelector.h"


using namespace Konclude;
using namespace Konclude::Logger;
using namespace Konclude::Utilities;
using namespace Konclude::Utilities::Memory;
using namespace Konclude::Control::Loader;
using namespace Konclude::Control::Interface::CommandLine;




int main(int argc, char *argv[])
{

	QCoreApplication a(argc, argv);

	CLogger *logger = CLogger::getInstance();
	int exitCode = 0;

	try {

		QString koncludeString(QString("%1 - %2").arg(CKoncludeInfo::getKoncludeName()).arg(CKoncludeInfo::getKoncludeNameExtension()));

		LOG(INFO,"::Konclude::Main","Starting Konclude ... ",0);
		LOG(INFO,"::Konclude::Main",koncludeString,0);
		LOG(INFO,"::Konclude::Main",QString("%1, %2, Version %3 (%4)\r\n").arg(CKoncludeInfo::getKoncludeDescription()).arg(CKoncludeInfo::getKoncludeBitPlatformString()).arg(CKoncludeInfo::getKoncludeVersionString()).arg(CKoncludeInfo::getKoncludeCompilationDateString()),0);

		QString allocatorTuning = CSystemAllocatorTuning::applyTuning();
		if (!allocatorTuning.isEmpty()) {
			LOG(INFO,"::Konclude::Main",allocatorTuning,0);
		}

		CLoaderFactory *loaderFactory = new CDefaultLoaderFactory();

		QStringList arguments = CCommandLineLoader::getEncodedArguments(argc,argv);

		CCommandLinePreparationTranslatorSelector transSelector(loaderFactory);
		arguments = transSelector.translateArguments(arguments);

		CCommandLineLoader *cmdLineLoader = new CCommandLineLoader(arguments,false);
		cmdLineLoader->init(loaderFactory);

		cmdLineLoader->load();
		exitCode = a.exec();
		// Tasks started with CConcurrentTaskScheduler::run (e.g., the label association
		// indexing of the representative cache) are not awaited by the interface that
		// answers the request. They use the reasoner's data and log through the logger,
		// so they have to finish before both are destroyed.
		Konclude::Concurrent::CConcurrentTaskScheduler::waitForRunningTasks();
		cmdLineLoader->exit();
		delete cmdLineLoader;
		delete loaderFactory;



		LOG(INFO,"::Konclude::Main",logTr("Stopping Konclude ... ."),0);

	} catch (...) {
		LOG(CATASTROPHIC,"::Konclude::Main",logTr("Stop because of an unknown catastrophic error."),0);
	}

	logger->shutdownLogger();

	// Return the exit code recorded by the conformance test runner (0 when green,
	// non-zero when there were failing/unstable tests) so CI can react to it.
	// The exit code an interface set (non-zero when, e.g., an ontology could not be read) takes
	// precedence.
	return exitCode != 0 ? exitCode : CConformanceLoader::getLastTestExitCode();
}


#endif // KONCLUDE_COMPILE_JNI_INTERFACE