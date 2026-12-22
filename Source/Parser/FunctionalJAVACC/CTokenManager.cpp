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

#include "CTokenManager.h"


namespace Konclude {

	namespace Parser {

		namespace FunctionalJAVACC {

			CTokenManager::CTokenManager() {
				mAnnotationSkipping = false;
				mSkippedAnnotationCount = 0;
			}


			CTokenManager* CTokenManager::setAnnotationSkipping(bool skipping) {
				mAnnotationSkipping = skipping;
				return this;
			}

			bool CTokenManager::isAnnotationSkipping() const {
				return mAnnotationSkipping;
			}

			cint64 CTokenManager::getSkippedAnnotationCount() const {
				return mSkippedAnnotationCount;
			}


			bool CTokenManager::skipAnnotationContent(CharStream* stream, CTokenBase* token) {
				if (!mAnnotationSkipping) {
					return false;
				}
				if (!skipBlanksAndCommentsToOpenBracket(stream)) {
					// no parenthesised content, the parser reports the syntax error
					return false;
				}
				// an unbalanced content ends the input, the parser then reports the missing close bracket
				skipToMatchingCloseBracket(stream);
				token->setContentSkipped(true);
				++mSkippedAnnotationCount;
				return true;
			}


			bool CTokenManager::skipBlanksAndCommentsToOpenBracket(CharStream* stream) {
				while (!stream->endOfInput()) {
					JAVACC_CHAR_TYPE character = stream->CharStream::readChar();
					if (character == '(') {
						return true;
					} else if (character == '#') {
						skipToCharacter(stream, '\n', false);
					} else if (character != ' ' && character != '\t' && character != '\n' && character != '\r') {
						stream->backup(1);
						return false;
					}
				}
				return false;
			}


			bool CTokenManager::skipToMatchingCloseBracket(CharStream* stream) {
				cint64 depth = 1;
				while (!stream->endOfInput()) {
					JAVACC_CHAR_TYPE character = stream->CharStream::readChar();
					if (character == ')') {
						if (--depth == 0) {
							return true;
						}
					} else if (character == '(') {
						++depth;
					} else if (character == '"') {
						// quoted strings escape the quote and the backslash with a backslash
						skipToCharacter(stream, '"', true);
					} else if (character == '<') {
						// full IRIs may contain parentheses and number signs
						skipToCharacter(stream, '>', false);
					} else if (character == '#') {
						skipToCharacter(stream, '\n', false);
					}
				}
				return false;
			}


			bool CTokenManager::skipToCharacter(CharStream* stream, JAVACC_CHAR_TYPE endCharacter, bool escaping) {
				while (!stream->endOfInput()) {
					JAVACC_CHAR_TYPE character = stream->CharStream::readChar();
					if (character == endCharacter) {
						return true;
					} else if (escaping && character == '\\' && !stream->endOfInput()) {
						stream->CharStream::readChar();
					}
				}
				return false;
			}

		}; // end namespace FunctionalJAVACC

	}; // end namespace Parser

}; // end namespace Konclude
