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

#ifndef KONCLUDE_PARSER_FUNCTIONALJAVACC_CTOKENMANAGER_H
#define KONCLUDE_PARSER_FUNCTIONALJAVACC_CTOKENMANAGER_H


// Libraries includes
#include <QString>


// Namespace includes
#include "FunctionalJAVACCSettings.h"


#include "CTokenBase.h"
#include "CharStream.h"


// Other includes


// Logger includes
#include "Logger/CLogger.h"

using namespace Konclude::Logger;



namespace Konclude {

	namespace Parser {

		namespace FunctionalJAVACC {


			/*!
			 *
			 *		\class		CTokenManager
			 *		\author		Andreas Steigmiller
			 *		\version	0.1
			 *		\brief		Konclude specific part of the generated token manager
			 *
			 *		Annotations are never used for reasoning. If annotation skipping is activated, the lexical
			 *		actions of the annotation keywords consume the parenthesised content of the annotation
			 *		directly from the character stream (balanced parentheses outside of IRIs, quoted strings and
			 *		comments), such that no tokens, strings or expressions are created for it. The scan calls
			 *		CharStream::readChar non-virtually (the character stream is never subclassed), such that the
			 *		call per character can be inlined.
			 *
			 */
			class CTokenManager {
				// public methods
				public:
					//! Constructor
					CTokenManager();

					CTokenManager* setAnnotationSkipping(bool skipping);
					bool isAnnotationSkipping() const;

					//! Returns the number of annotations and annotation axioms whose content was skipped
					cint64 getSkippedAnnotationCount() const;

				// protected methods
				protected:
					//! Consumes the parenthesised content that follows an annotation keyword token if annotation skipping is activated
					bool skipAnnotationContent(CharStream* stream, CTokenBase* token);

				// protected variables
				protected:
					bool mAnnotationSkipping;
					cint64 mSkippedAnnotationCount;

				// private methods
				private:
					bool skipBlanksAndCommentsToOpenBracket(CharStream* stream);
					bool skipToMatchingCloseBracket(CharStream* stream);
					bool skipToCharacter(CharStream* stream, JAVACC_CHAR_TYPE endCharacter, bool escaping);

				// private variables
				private:

			};

		}; // end namespace FunctionalJAVACC

	}; // end namespace Parser

}; // end namespace Konclude

#endif // KONCLUDE_PARSER_FUNCTIONALJAVACC_CTOKENMANAGER_H
