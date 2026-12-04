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

#ifndef KONCLUDE_CONCURRENT_CALLBACK_CCALLBACKDATA_H
#define KONCLUDE_CONCURRENT_CALLBACK_CCALLBACKDATA_H

// Namespace includes
#include "CallbackSettings.h"
#include "CCallbackDataContext.h"

// Library includes

// Other includes
#include "Utilities/Container/CLinker.h"

// Logger includes


namespace Konclude {

	using namespace Utilities::Container;

	namespace Concurrent {

		namespace Callback {


			/*! 
			 *
			 *		\class		CCallbackData
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		TODO
			 *
			 */
			class CCallbackData : public CLinkerBase<CCallbackData*,CCallbackData> {

				// public methods
				public:
					//! Constructor
					CCallbackData(CCallbackDataContext* callbackContext = nullptr);
					//! Destructor
					virtual ~CCallbackData();

					virtual void doCallback() = 0;

					void setCallbackDataContext(CCallbackDataContext* callbackContext);
					CCallbackDataContext* getCallbackDataContext();
					CCallbackDataContext* takeCallbackDataContext();

					//! Records that the task behind this callback stopped with an error (e.g., out of memory), so the receiver does not take its partial data as a result.
					CCallbackData* setTaskCalculationError(qint64 errorCode);
					bool hasTaskCalculationError();
					qint64 getTaskCalculationErrorCode();

				// protected methods
				protected:

				// protected variables
				protected:
					CCallbackDataContext* mContext;
					bool mTaskCalculationError;
					qint64 mTaskCalculationErrorCode;

				// private methods
				private:

				// private variables
				private:
			};

		}; // end namespace Callback

	}; // end namespace Concurrent

}; // end namespace Konclude

#endif // KONCLUDE_CONCURRENT_CALLBACK_CCALLBACKDATA_H
