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

#ifndef KONCLUDE_LOGGER_COREFILEPRINTLOGOBSERVER_H
#define KONCLUDE_LOGGER_COREFILEPRINTLOGOBSERVER_H


// Libraries includes
#include <QSet>
#include <QStringList>
#include <QFile>
#include <QDir>
#include <QMutex>
#include <QMutexLocker>

// Namespace includes
#include "CAbstractLogObserver.h"
#include "CLogger.h"


// Other includes
#include <iostream>


// Logger includes


namespace Konclude {

	namespace Logger {


		/*! 
		*
		*		\class		COREFilePrintLogObserver
		*		\author		Andreas Steigmiller
		*		\version	0.1
		*		\brief		Writes the log messages to a file, which is closed after each message. The logger thread writes the
		*					messages and the ORE batch loader closes the file from its own thread, i.e., the file is guarded by a mutex.
		*
		*/
		class COREFilePrintLogObserver : public CAbstractLogObserver {

			public:
				COREFilePrintLogObserver(const QString& outputFileString);
				virtual ~COREFilePrintLogObserver();

				virtual void postLogMessage(CLogMessage *message);

				void flushLogging();
				void closeOutputFile();
				void forcedPathCreated(const QString& filePath);


			private:
				void closeOutputFileUnlocked();

				QMutex mOutputFileMutex;
				QString mOutputFileString;
				QFile mOutputFile;
				bool mOutputFileOpened;
				double mMinLogLevel;
				double mMaxLogLevel;
		
		};

	}; // end namespace Logger

}; // end namespace Konclude

#endif // KONCLUDE_LOGGER_COREFILEPRINTLOGOBSERVER_H
