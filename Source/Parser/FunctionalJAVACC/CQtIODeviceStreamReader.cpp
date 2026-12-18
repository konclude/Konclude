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

#include "CQtIODeviceStreamReader.h"

#include <QTextCodec>


namespace Konclude {

	namespace Parser {

		namespace FunctionalJAVACC {

			CQtIODeviceStreamReader::CQtIODeviceStreamReader(QIODevice* device) : mDevice(device) {
				mDecoder = QTextCodec::codecForName("UTF-8")->makeDecoder();
				mByteBuffer.resize(1024 * 1024);
				mConvPosition = 0;
			}


			CQtIODeviceStreamReader::~CQtIODeviceStreamReader() {
				delete mDecoder;
			}


			bool CQtIODeviceStreamReader::fillConversionBuffer() {
				mConvBuffer.clear();
				mConvPosition = 0;
				// a block can end inside a multi-byte sequence, then the decoder returns nothing for it
				while (mConvBuffer.isEmpty() && !mDevice->atEnd()) {
					qint64 readByteCount = mDevice->read(mByteBuffer.data(), mByteBuffer.size());
					if (readByteCount <= 0) {
						return false;
					}
					mConvBuffer = mDecoder->toUnicode(mByteBuffer.constData(), (int)readByteCount);
				}
				return !mConvBuffer.isEmpty();
			}


			size_t CQtIODeviceStreamReader::read(JAVACC_CHAR_TYPE *bufptr, int offset, size_t len) {
				size_t readSize = 0;
				while (readSize < len) {
					if (mConvPosition >= mConvBuffer.length() && !fillConversionBuffer()) {
						break;
					}
					size_t copyLength = qMin(len - readSize, (size_t)(mConvBuffer.length() - mConvPosition));
					const QChar* convData = mConvBuffer.constData() + mConvPosition;
					JAVACC_CHAR_TYPE* targetData = bufptr + offset + readSize;
					for (size_t i = 0; i < copyLength; ++i) {
						targetData[i] = convData[i].unicode();
					}
					mConvPosition += (int)copyLength;
					readSize += copyLength;
				}
				return readSize;
			}

			bool CQtIODeviceStreamReader::endOfInput() {
				return mConvPosition >= mConvBuffer.length() && mDevice->atEnd();
			}


		}; // end namespace FunctionalJAVACC

	}; // end namespace Parser

}; // end namespace Konclude
