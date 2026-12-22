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

#include "COWL2FunctionalJAVACCOntologyStreamParser.h"


namespace Konclude {

	namespace Parser {

		namespace FunctionalJAVACC {


			COWL2FunctionalJAVACCOntologyStreamParser::COWL2FunctionalJAVACCOntologyStreamParser(COntologyBuilder* ontologyBuilder) : mOntologyBuilder(ontologyBuilder) {
				mError = false;
				mParsingError = false;
				mAnnotationSkipping = false;
			}


			COWL2FunctionalJAVACCOntologyStreamParser* COWL2FunctionalJAVACCOntologyStreamParser::setAnnotationSkipping(bool skipping) {
				mAnnotationSkipping = skipping;
				return this;
			}

			bool COWL2FunctionalJAVACCOntologyStreamParser::isAnnotationSkipping() const {
				return mAnnotationSkipping;
			}


			bool COWL2FunctionalJAVACCOntologyStreamParser::parseOntology(const QString& fileString) {
				QFile file(fileString);
				mError = false;
				if (file.open(QIODevice::ReadOnly)) {
					mError = !parseOntology(&file);
					file.close();
				} else {
					mError = true;
					mErrorString = QString("File '%1' does not exist or cannot be opened.").arg(fileString);
				}
				return !mError;
			}

			bool COWL2FunctionalJAVACCOntologyStreamParser::parseOntology(QIODevice* ioDevice) {
				mStreamReader = new CQtIODeviceStreamReader(ioDevice);
				mCharStream = new CharStream(mStreamReader);
				mTokenManager = new COWL2FunctionalStyleParserTokenManager(mCharStream);
				mTokenManager->setAnnotationSkipping(mAnnotationSkipping);
				mErrorHandler = new COWL2FunctionalStyleParserErrorHandler();
				mParser = new CConcreteOWL2FunctionalStyleParser(mOntologyBuilder,mTokenManager);
				mParser->setErrorHandler(mErrorHandler);
				mParser->ontologyDocument();
				mError = mParsingError = mErrorHandler->hasError();
				mErrorString = mParsingErrorString = mErrorHandler->getErrorString();
				if (!mError && mTokenManager->hasLexicalError()) {					
					mError = mParsingError = true;
					mErrorString = mParsingErrorString = QString("Lexical error encountered");
				}
				cint64 skippedHasKeyAxiomCount = mParser->getSkippedHasKeyAxiomCount();
				if (skippedHasKeyAxiomCount > 0 && !mParsingError) {
					LOG(WARN,"::Konclude::Parser::FunctionalJAVACC::OntologyStreamParser",logTr("Skipped %1 HasKey axiom(s), keys are not supported and reasoning results may be incomplete.").arg(skippedHasKeyAxiomCount),this);
				}
				cint64 skippedDLSafeRuleCount = mParser->getSkippedDLSafeRuleCount();
				if (skippedDLSafeRuleCount > 0 && !mParsingError) {
					LOG(WARN,"::Konclude::Parser::FunctionalJAVACC::OntologyStreamParser",logTr("Skipped %1 DL-safe rule(s) with unsupported atoms (built-in, data range, data property or class atoms on individuals), reasoning results may be incomplete.").arg(skippedDLSafeRuleCount),this);
				}
				cint64 skippedAnnotationCount = mTokenManager->getSkippedAnnotationCount();
				if (skippedAnnotationCount > 0 && !mParsingError) {
					LOG(INFO,"::Konclude::Parser::FunctionalJAVACC::OntologyStreamParser",logTr("Skipped the content of %1 annotation(s) without checking it, annotations are not used for reasoning.").arg(skippedAnnotationCount),this);
				}
				// the parser deletes the token manager and the token manager the character stream, but the
				// stream reader and the error handler that are passed in are owned here
				delete mParser;
				delete mStreamReader;
				delete mErrorHandler;
				return !mParsingError;
			}


			QString COWL2FunctionalJAVACCOntologyStreamParser::getParsingErrorString() {
				return mParsingErrorString;
			}

			bool COWL2FunctionalJAVACCOntologyStreamParser::hasParsingError() {
				return mParsingError;
			}

			QString COWL2FunctionalJAVACCOntologyStreamParser::getErrorString() {
				return mErrorString;
			}

			bool COWL2FunctionalJAVACCOntologyStreamParser::hasError() {
				return mError;
			}


		}; // end namespace FunctionalJAVACC

	}; // end namespace Parser

}; // end namespace Konclude
