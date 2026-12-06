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

#include "CSaturationATMOSTMergingReservation.h"


namespace Konclude {

	namespace Reasoner {

		namespace Kernel {

			namespace Process {


				CSaturationATMOSTMergingReservation::CSaturationATMOSTMergingReservation(CContext* context) : mContext(context),mLastGroupId(0),mSuccessorGroupHash(context),mTestMergingList(context) {
				}


				CSaturationATMOSTMergingReservation* CSaturationATMOSTMergingReservation::beginTestMergings() {
					mTestMergingList.clear();
					return this;
				}


				bool CSaturationATMOSTMergingReservation::isMergingBlocked(CIndividualSaturationProcessNode* node1, CRole* creationRole1, CIndividualSaturationProcessNode* node2, CRole* creationRole2) {
					cint64 group1 = mSuccessorGroupHash.value(CSuccessorKey(node1,creationRole1),0);
					cint64 group2 = mSuccessorGroupHash.value(CSuccessorKey(node2,creationRole2),0);
					return (group1 != 0 || group2 != 0) && group1 != group2;
				}


				CSaturationATMOSTMergingReservation* CSaturationATMOSTMergingReservation::addRequiredTestMerging(CIndividualSaturationProcessNode* node1, CRole* creationRole1, CIndividualSaturationProcessNode* node2, CRole* creationRole2) {
					mTestMergingList.append(QPair<CSuccessorKey,CSuccessorKey>(CSuccessorKey(node1,creationRole1),CSuccessorKey(node2,creationRole2)));
					return this;
				}


				CSaturationATMOSTMergingReservation* CSaturationATMOSTMergingReservation::commitTestMergings() {
					for (cint64 i = 0; i < mTestMergingList.size(); ++i) {
						joinGroups(mTestMergingList.at(i).first,mTestMergingList.at(i).second);
					}
					return beginTestMergings();
				}


				void CSaturationATMOSTMergingReservation::joinGroups(const CSuccessorKey& key1, const CSuccessorKey& key2) {
					cint64 group1 = mSuccessorGroupHash.value(key1,0);
					cint64 group2 = mSuccessorGroupHash.value(key2,0);
					if (group1 == 0 && group2 == 0) {
						cint64 newGroup = ++mLastGroupId;
						mSuccessorGroupHash.insert(key1,newGroup);
						mSuccessorGroupHash.insert(key2,newGroup);
					} else if (group1 == 0) {
						mSuccessorGroupHash.insert(key1,group2);
					} else if (group2 == 0) {
						mSuccessorGroupHash.insert(key2,group1);
					} else if (group1 != group2) {
						CPROCESSLIST<CSuccessorKey> relabelKeyList(mContext);
						for (CPROCESSHASH<CSuccessorKey,cint64>::const_iterator it = mSuccessorGroupHash.constBegin(), itEnd = mSuccessorGroupHash.constEnd(); it != itEnd; ++it) {
							if (it.value() == group2) {
								relabelKeyList.append(it.key());
							}
						}
						for (cint64 i = 0; i < relabelKeyList.size(); ++i) {
							mSuccessorGroupHash.insert(relabelKeyList.at(i),group1);
						}
					}
				}


			}; // end namespace Process

		}; // end namespace Kernel

	}; // end namespace Reasoner

}; // end namespace Konclude
