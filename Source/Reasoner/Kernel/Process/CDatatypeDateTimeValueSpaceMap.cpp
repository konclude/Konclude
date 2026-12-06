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

#include "CDatatypeDateTimeValueSpaceMap.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Process {


				CDatatypeDateTimeValueSpaceMap::CDatatypeDateTimeValueSpaceMap(CProcessContext* processContext) : CDatatypeCompareValueSpaceMap(processContext) {
				}


				CDatatypeDateTimeValueSpaceMap* CDatatypeDateTimeValueSpaceMap::initDatatypeDateTimeValueSpaceMap(CDatatypeValueSpaceDateTimeType* valueSpaceType) {
					CPROCESSMAP<CDatatypeCompareValueSpaceMapArranger,CDatatypeCompareValueSpaceMapData>::clear();
					mAbsoluteMinimumExclusionValue = nullptr;
					mAbsoluteMaximumExclusionValue = nullptr;

					excludeMinimum(valueSpaceType->getMinimumDataLiteralDateTimeValue(),true,nullptr);
					excludeMaximum(valueSpaceType->getMaximumDataLiteralDateTimeValue(),true,nullptr);
					return this;
				}


				bool CDatatypeDateTimeValueSpaceMap::representsInfinitelyManyValues(CDataLiteralCompareValue* leftValueExcluded, CDataLiteralCompareValue* rightValueExcluded) {
					CDataLiteralDateTimeValue* dateTimeLeftValue = dynamic_cast<CDataLiteralDateTimeValue*>(leftValueExcluded);
					CDataLiteralDateTimeValue* dateTimeRightValue = dynamic_cast<CDataLiteralDateTimeValue*>(rightValueExcluded);
					if (dateTimeLeftValue->isFirstDateTime()) {
						return true;
					}
					if (dateTimeRightValue->isLastDateTime()) {
						return true;
					}
					return false;
				}

				bool CDatatypeDateTimeValueSpaceMap::representsInfinitelyManyValues(CDataLiteralCompareValue* value) {
					return false;
				}

				bool CDatatypeDateTimeValueSpaceMap::getValueCopy(CDataLiteralCompareValue* valueCopyInto, CDataLiteralCompareValue* valueCopyFrom) {
					CDataLiteralDateTimeValue* dateTimeValueCopyInto = dynamic_cast<CDataLiteralDateTimeValue*>(valueCopyInto); 
					CDataLiteralDateTimeValue* dateTimeValueCopyFrom = dynamic_cast<CDataLiteralDateTimeValue*>(valueCopyFrom);
					dateTimeValueCopyInto->initValue(dateTimeValueCopyFrom);
					return true;
				}

				bool CDatatypeDateTimeValueSpaceMap::getValueNext(CDataLiteralCompareValue* valueNext, CDataLiteralCompareValue* valueLast) {
					CDataLiteralDateTimeValue* dateTimeValueNext = dynamic_cast<CDataLiteralDateTimeValue*>(valueNext);
					CDataLiteralDateTimeValue* dateTimeValueLast = dynamic_cast<CDataLiteralDateTimeValue*>(valueLast);

					dateTimeValueNext->initValue(dateTimeValueLast);
					dateTimeValueNext->incrementDateTimeValue();
					return true;
				}


				cuint64 CDatatypeDateTimeValueSpaceMap::getIntervalValueCount(CDataLiteralCompareValue* leftValueExcluded, CDataLiteralCompareValue* rightValueExcluded) {
					CDataLiteralDateTimeValue* dateTimeLeftValue = dynamic_cast<CDataLiteralDateTimeValue*>(leftValueExcluded);
					CDataLiteralDateTimeValue* dateTimeRightValue = dynamic_cast<CDataLiteralDateTimeValue*>(rightValueExcluded);
					// the values are ordered by second and then by time zone offset, each second has one value per offset
					const cint64 minOffset = CDataLiteralDateTimeValue::MINIMUM_TIME_ZONE_OFFSET;
					const cint64 maxOffset = CDataLiteralDateTimeValue::MAXIMUM_TIME_ZONE_OFFSET;
					const cint64 offsetsPerSecond = maxOffset-minOffset+1;
					cint64 leftOffset = dateTimeLeftValue->getTimeZoneOffset();
					cint64 rightOffset = dateTimeRightValue->getTimeZoneOffset();
					cint64 secondsBetween = dateTimeLeftValue->getDateTimeValue().secsTo(dateTimeRightValue->getDateTimeValue());
					cint64 valueCount = 0;
					if (secondsBetween <= 0) {
						valueCount = rightOffset-leftOffset-1;
					} else {
						// the remaining offsets of the left second, the full seconds in between, the first offsets of the right second
						valueCount = (maxOffset-leftOffset) + (secondsBetween-1)*offsetsPerSecond + (rightOffset-minOffset);
					}
					if (valueCount < 0) {
						valueCount = 0;
					}
					return (cuint64)valueCount;
				}



			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
