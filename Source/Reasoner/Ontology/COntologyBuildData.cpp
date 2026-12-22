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

#include "COntologyBuildData.h"


namespace Konclude {

	namespace Reasoner {

		namespace Ontology {


			COntologyBuildData::COntologyBuildData(COntologyContext* ontoContext) : mExpressionCounter(ontoContext) {
				mOntoContext = ontoContext;
				
				CMemoryAllocationManager* memAllocMan = CContext::getMemoryAllocationManager(mOntoContext);
				mTellAxiomSet = CObjectParameterizingAllocator< CONTOLOGYAXIOMSET<CAxiomExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mRetractAxiomSet = CObjectParameterizingAllocator< CONTOLOGYAXIOMSET<CAxiomExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				
				mTellUpdatedAxiomSet = CObjectParameterizingAllocator< CONTOLOGYAXIOMSET<CAxiomExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mRetractUpdatedAxiomSet = CObjectParameterizingAllocator< CONTOLOGYAXIOMSET<CAxiomExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
	
				mChangeAxiomList = CObjectParameterizingAllocator< CONTOLOGYAXIOMLIST< QPair<CAxiomExpression*,bool> >,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mChangeUpdatedAxiomList = CObjectParameterizingAllocator< CONTOLOGYAXIOMLIST< QPair<CAxiomExpression*,bool> >,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				
				mDeclarationAxiomSet = CObjectParameterizingAllocator< CBUILDSET<CDeclarationAxiomExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);

				mTopClassExpression = nullptr;
				mBottomClassExpression = nullptr;

				mTopDataRangeExpression = nullptr;
				mBottomDataRangeExpression = nullptr;

				mTopObjPropExpression = nullptr;
				mBottomObjPropExpression = nullptr;

				mTopDataPropExpression = nullptr;
				mBottomDataPropExpression = nullptr;

				mExpressionBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CExpressionHasher,CBuildExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mClassBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CClassExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mObjectPropertyBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CObjectPropertyExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mIndividualBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CNamedIndividualExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mAnoIndividualBuildHash = CObjectParameterizingAllocator< CBUILDHASH<QPair<CStringRefStringHasher,CStringRefStringHasher>,CAnonymousIndividualExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mDatatypeIRIDatatypeBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CDatatypeExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mDataPropertyBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CDataPropertyExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mDataLexicalValueBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CDataLexicalValueExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mFacetIRIFacetBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,CDataFacetExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				
				mInheritedExpressionBuildCount = 0;
				mInheritedBuildConceptCount = 0;
				mInheritedBuildObjectRoleCount = 0;
				mInheritedBuildIndividualCount = 0;
				mInheritedBuildDataRoleCount = 0;
				mInheritedBuildDatatypeCount = 0;
				mInheritedBuildDataLexicalValueCount = 0;
				mExpressionBuildListContainer = CObjectParameterizingAllocator< CBUILDLIST<CBuildExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);

				mInverseObjectPropertyHash = CObjectParameterizingAllocator< CBUILDHASH<CObjectPropertyTermExpression*,CObjectPropertyTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mInverseObjectPropertyList = CObjectParameterizingAllocator< CBUILDLIST< QPair<CObjectPropertyTermExpression*,CObjectPropertyTermExpression*> >,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				
				mIndividualVariableIDHash = CObjectParameterizingAllocator< CBUILDHASH<CObjectIndividualVariableExpression*,cint64>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mNominalIndividualVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<QPair<CStringRefStringHasher,cint64>,CObjectIndividualVariableExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				
				mBuildConceptSet = CObjectParameterizingAllocator< CBUILDSET<CClassTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildObjectRoleSet = CObjectParameterizingAllocator< CBUILDSET<CObjectPropertyTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildIndividualSet = CObjectParameterizingAllocator< CBUILDSET<CIndividualTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDataRoleSet = CObjectParameterizingAllocator< CBUILDSET<CDataPropertyTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDatatypeSet = CObjectParameterizingAllocator< CBUILDSET<CDatatypeExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDataRangesSet = CObjectParameterizingAllocator< CBUILDSET<CDataRangeTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);

				mBuildConceptList = CObjectParameterizingAllocator< CBUILDLIST<CClassTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildObjectRoleList = CObjectParameterizingAllocator< CBUILDLIST<CObjectPropertyTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildIndividualList = CObjectParameterizingAllocator< CBUILDLIST<CIndividualTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDataRoleList = CObjectParameterizingAllocator< CBUILDLIST<CDataPropertyTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDatatypeList = CObjectParameterizingAllocator< CBUILDLIST<CDatatypeExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDataLexicalValueList = CObjectParameterizingAllocator< CBUILDLIST<CDataLexicalValueExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);
				mBuildDataRangesList = CObjectParameterizingAllocator< CBUILDLIST<CDataRangeTermExpression*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);


				mImportDataHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher,COntologyImportData*>,CContext* >::allocateAndConstructAndParameterize(memAllocMan,mOntoContext);



				mNamedIndividualVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CIndividualVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);
				mAnonymousIndividualVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CIndividualVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);
				mClassVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CClassVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);
				mObjectPropertyVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CObjectPropertyVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);
				mDataPropertyVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CDataPropertyVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);

				mDataValueVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CDataValueVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);
				mDataLiteralVariableBuildHash = CObjectParameterizingAllocator< CBUILDHASH<CStringRefStringHasher, CDataLiteralVariableExpression*>, CContext* >::allocateAndConstructAndParameterize(memAllocMan, mOntoContext);

				mAxiomNumber = 0;
				mEntityNumber = 0;
			}



			COntologyBuildData::~COntologyBuildData() {
				CMemoryAllocationManager* memAllocMan = CContext::getMemoryAllocationManager(mOntoContext);

				// The expressions built for this ontology are deleted with it; those before the
				// inherited counts were copied from the referenced ontology, which deletes them itself.
				// An expression can be in more than one list, a class term in the expression list and
				// in the concept list, so each is deleted once. No expression deletes others. (#45)
				QSet<CBuildExpression*> ownExpressionSet;
				for (cint64 i = mInheritedExpressionBuildCount; i < mExpressionBuildListContainer->count(); ++i) {
					ownExpressionSet.insert(mExpressionBuildListContainer->at(i));
				}
				for (cint64 i = mInheritedBuildConceptCount; i < mBuildConceptList->count(); ++i) {
					ownExpressionSet.insert(mBuildConceptList->at(i));
				}
				for (cint64 i = mInheritedBuildObjectRoleCount; i < mBuildObjectRoleList->count(); ++i) {
					ownExpressionSet.insert(mBuildObjectRoleList->at(i));
				}
				for (cint64 i = mInheritedBuildIndividualCount; i < mBuildIndividualList->count(); ++i) {
					ownExpressionSet.insert(mBuildIndividualList->at(i));
				}
				for (cint64 i = mInheritedBuildDataRoleCount; i < mBuildDataRoleList->count(); ++i) {
					ownExpressionSet.insert(mBuildDataRoleList->at(i));
				}
				for (cint64 i = mInheritedBuildDatatypeCount; i < mBuildDatatypeList->count(); ++i) {
					ownExpressionSet.insert(mBuildDatatypeList->at(i));
				}
				for (cint64 i = mInheritedBuildDataLexicalValueCount; i < mBuildDataLexicalValueList->count(); ++i) {
					ownExpressionSet.insert(mBuildDataLexicalValueList->at(i));
				}
				ownExpressionSet.remove(nullptr);
				qDeleteAll(ownExpressionSet);
				COPADestroyAndRelease(mTellAxiomSet,memAllocMan);
				COPADestroyAndRelease(mRetractAxiomSet,memAllocMan);
				COPADestroyAndRelease(mTellUpdatedAxiomSet,memAllocMan);
				COPADestroyAndRelease(mRetractUpdatedAxiomSet,memAllocMan);

				COPADestroyAndRelease(mChangeAxiomList,memAllocMan);
				COPADestroyAndRelease(mChangeUpdatedAxiomList,memAllocMan);


				COPADestroyAndRelease(mDeclarationAxiomSet,memAllocMan);

				COPADestroyAndRelease(mExpressionBuildHash,memAllocMan);
				COPADestroyAndRelease(mClassBuildHash,memAllocMan);
				COPADestroyAndRelease(mObjectPropertyBuildHash,memAllocMan);
				COPADestroyAndRelease(mIndividualBuildHash,memAllocMan);
				COPADestroyAndRelease(mAnoIndividualBuildHash,memAllocMan);
				COPADestroyAndRelease(mDatatypeIRIDatatypeBuildHash,memAllocMan);
				COPADestroyAndRelease(mExpressionBuildListContainer,memAllocMan);
				COPADestroyAndRelease(mDataPropertyBuildHash,memAllocMan);
				COPADestroyAndRelease(mDataLexicalValueBuildHash,memAllocMan);
				COPADestroyAndRelease(mFacetIRIFacetBuildHash,memAllocMan);

				COPADestroyAndRelease(mInverseObjectPropertyHash,memAllocMan);
				COPADestroyAndRelease(mInverseObjectPropertyList,memAllocMan);
				COPADestroyAndRelease(mIndividualVariableIDHash,memAllocMan);
				COPADestroyAndRelease(mNominalIndividualVariableBuildHash, memAllocMan);
				COPADestroyAndRelease(mNamedIndividualVariableBuildHash, memAllocMan);
				COPADestroyAndRelease(mAnonymousIndividualVariableBuildHash, memAllocMan);
				COPADestroyAndRelease(mClassVariableBuildHash, memAllocMan);
				COPADestroyAndRelease(mObjectPropertyVariableBuildHash, memAllocMan);
				COPADestroyAndRelease(mDataPropertyVariableBuildHash, memAllocMan);

				COPADestroyAndRelease(mBuildConceptSet,memAllocMan);
				COPADestroyAndRelease(mBuildObjectRoleSet,memAllocMan);
				COPADestroyAndRelease(mBuildIndividualSet,memAllocMan);
				COPADestroyAndRelease(mBuildDataRoleSet,memAllocMan);
				COPADestroyAndRelease(mBuildDatatypeSet,memAllocMan);
				COPADestroyAndRelease(mBuildDataRangesSet,memAllocMan);
				COPADestroyAndRelease(mDataValueVariableBuildHash, memAllocMan);
				COPADestroyAndRelease(mDataLiteralVariableBuildHash, memAllocMan);

				COPADestroyAndRelease(mBuildConceptList,memAllocMan);
				COPADestroyAndRelease(mBuildObjectRoleList,memAllocMan);
				COPADestroyAndRelease(mBuildDataRoleList,memAllocMan);
				COPADestroyAndRelease(mBuildIndividualList,memAllocMan);
				COPADestroyAndRelease(mBuildDatatypeList,memAllocMan);
				COPADestroyAndRelease(mBuildDataLexicalValueList,memAllocMan);
				COPADestroyAndRelease(mBuildDataRangesList,memAllocMan);

				COPADestroyAndRelease(mImportDataHash,memAllocMan);
			}



			COntologyBuildData* COntologyBuildData::referenceBuildData(COntologyBuildData* buildData) {
				*mTellAxiomSet = *buildData->mTellAxiomSet;
				*mRetractAxiomSet = *buildData->mRetractAxiomSet;

				mTellUpdatedAxiomSet->clear();
				mRetractUpdatedAxiomSet->clear();

				*mChangeAxiomList = *buildData->mChangeAxiomList;
				mChangeUpdatedAxiomList->clear();

				//*mTellUpdatedAxiomSet = *buildData->mTellUpdatedAxiomSet;
				//*mRetractUpdatedAxiomSet = *buildData->mRetractUpdatedAxiomSet;
				
				// the preprocessing of an ontology version fills mDeclarationAxiomSet, i.e. it is referenced with the preprocessing data


				mTopClassExpression = buildData->mTopClassExpression;
				mBottomClassExpression = buildData->mBottomClassExpression;

				mTopDataRangeExpression = buildData->mTopDataRangeExpression;
				mBottomDataRangeExpression = buildData->mBottomDataRangeExpression;

				mTopObjPropExpression = buildData->mTopObjPropExpression;
				mBottomObjPropExpression = buildData->mBottomObjPropExpression;

				mTopDataPropExpression = buildData->mTopDataPropExpression;
				mBottomDataPropExpression = buildData->mBottomDataPropExpression;

				*mExpressionBuildHash = *buildData->mExpressionBuildHash;
				*mClassBuildHash = *buildData->mClassBuildHash;
				*mObjectPropertyBuildHash = *buildData->mObjectPropertyBuildHash;
				*mIndividualBuildHash = *buildData->mIndividualBuildHash;
				*mAnoIndividualBuildHash = *buildData->mAnoIndividualBuildHash;
				*mDatatypeIRIDatatypeBuildHash = *buildData->mDatatypeIRIDatatypeBuildHash;
				*mDataPropertyBuildHash = *buildData->mDataPropertyBuildHash;
				*mDataLexicalValueBuildHash = *buildData->mDataLexicalValueBuildHash;
				*mFacetIRIFacetBuildHash = *buildData->mFacetIRIFacetBuildHash;

				*mExpressionBuildListContainer = *buildData->mExpressionBuildListContainer;
				mInheritedExpressionBuildCount = mExpressionBuildListContainer->count();

				*mInverseObjectPropertyHash = *buildData->mInverseObjectPropertyHash;
				*mInverseObjectPropertyList = *buildData->mInverseObjectPropertyList;

				*mIndividualVariableIDHash = *buildData->mIndividualVariableIDHash;
				*mNominalIndividualVariableBuildHash = *buildData->mNominalIndividualVariableBuildHash;
				*mNamedIndividualVariableBuildHash = *buildData->mNamedIndividualVariableBuildHash;
				*mAnonymousIndividualVariableBuildHash = *buildData->mAnonymousIndividualVariableBuildHash;
				*mDataValueVariableBuildHash = *buildData->mDataValueVariableBuildHash;
				*mDataLiteralVariableBuildHash = *buildData->mDataLiteralVariableBuildHash;
				*mClassVariableBuildHash = *buildData->mClassVariableBuildHash;
				*mObjectPropertyVariableBuildHash = *buildData->mObjectPropertyVariableBuildHash;
				*mDataPropertyVariableBuildHash = *buildData->mDataPropertyVariableBuildHash;

				*mBuildIndividualList = *buildData->mBuildIndividualList;
				*mBuildConceptList = *buildData->mBuildConceptList;
				*mBuildObjectRoleList = *buildData->mBuildObjectRoleList;
				*mBuildDataRoleList = *buildData->mBuildDataRoleList;
				*mBuildDatatypeList = *buildData->mBuildDatatypeList;
				*mBuildDataLexicalValueList = *buildData->mBuildDataLexicalValueList;
				mInheritedBuildIndividualCount = mBuildIndividualList->count();
				mInheritedBuildConceptCount = mBuildConceptList->count();
				mInheritedBuildObjectRoleCount = mBuildObjectRoleList->count();
				mInheritedBuildDataRoleCount = mBuildDataRoleList->count();
				mInheritedBuildDatatypeCount = mBuildDatatypeList->count();
				mInheritedBuildDataLexicalValueCount = mBuildDataLexicalValueList->count();
				*mBuildDataRangesList = *buildData->mBuildDataRangesList;

				*mImportDataHash = *buildData->mImportDataHash;

				mAxiomNumber = buildData->mAxiomNumber;
				mEntityNumber = buildData->mEntityNumber;

				mExpressionCounter.referenceBuildExpressionCounter(&buildData->mExpressionCounter);

				return this;
			}


			CBUILDHASH<CStringRefStringHasher,COntologyImportData*>* COntologyBuildData::getImportDataHash() {
				return mImportDataHash;
			}



			CONTOLOGYAXIOMSET<CAxiomExpression*>* COntologyBuildData::getTellAxiomSet() {
				return mTellAxiomSet;
			}

			CONTOLOGYAXIOMSET<CAxiomExpression*>* COntologyBuildData::getRetractAxiomSet() {
				return mRetractAxiomSet;
			}

			CONTOLOGYAXIOMSET<CAxiomExpression*>* COntologyBuildData::getUpdatedTellAxiomSet() {
				return mTellUpdatedAxiomSet;
			}

			CONTOLOGYAXIOMSET<CAxiomExpression*>* COntologyBuildData::getUpdatedRetractAxiomSet() {
				return mRetractUpdatedAxiomSet;
			}

			CONTOLOGYAXIOMLIST< QPair<CAxiomExpression*,bool> >* COntologyBuildData::getChangeAxiomList() {
				return mChangeAxiomList;
			}

			CONTOLOGYAXIOMLIST< QPair<CAxiomExpression*,bool> >* COntologyBuildData::getUpdatedChangeAxiomList() {
				return mChangeUpdatedAxiomList;
			}




			CBUILDSET<CDeclarationAxiomExpression*>* COntologyBuildData::getDeclarationAxiomSet() {
				return mDeclarationAxiomSet;
			}

			COntologyBuildData* COntologyBuildData::setDeclarationAxiomSet(const CBUILDSET<CDeclarationAxiomExpression*>& declarationAxiomSet) {
				*mDeclarationAxiomSet = declarationAxiomSet;
				return this;
			}


			CClassTermExpression* COntologyBuildData::getTopClassExpression() {
				return mTopClassExpression;
			}

			CClassTermExpression* COntologyBuildData::getBottomClassExpression() {
				return mBottomClassExpression;
			}



			CDataRangeTermExpression* COntologyBuildData::getTopDataRangeExpression() {
				return mTopDataRangeExpression;
			}

			CDataRangeTermExpression* COntologyBuildData::getBottomDataRangeExpression() {
				return mBottomDataRangeExpression;
			}



			CObjectPropertyTermExpression* COntologyBuildData::getTopObjectPropertyExpression() {
				return mTopObjPropExpression;
			}

			CObjectPropertyTermExpression* COntologyBuildData::getBottomObjectPropertyExpression() {
				return mBottomObjPropExpression;
			}


			CDataPropertyTermExpression* COntologyBuildData::getTopDataPropertyExpression() {
				return mTopDataPropExpression;
			}

			CDataPropertyTermExpression* COntologyBuildData::getBottomDataPropertyExpression() {
				return mBottomDataPropExpression;
			}



			COntologyBuildData* COntologyBuildData::setTopClassExpression(CClassTermExpression* topClassExp) {
				mTopClassExpression = topClassExp;
				return this;
			}

			COntologyBuildData* COntologyBuildData::setBottomClassExpression(CClassTermExpression* bottomClassExp) {
				mBottomClassExpression = bottomClassExp;
				return this;
			}


			COntologyBuildData* COntologyBuildData::setTopDataRangeExpression(CDataRangeTermExpression* dataRangeExp) {
				mTopDataRangeExpression = dataRangeExp;
				return this;
			}

			COntologyBuildData* COntologyBuildData::setBottomDataRangeExpression(CDataRangeTermExpression* dataRangeExp) {
				mBottomDataRangeExpression = dataRangeExp;
				return this;
			}



			COntologyBuildData* COntologyBuildData::setTopObjectPropertyExpression(CObjectPropertyTermExpression* topObjectPropertyExp) {
				mTopObjPropExpression = topObjectPropertyExp;
				return this;
			}

			COntologyBuildData* COntologyBuildData::setBottomObjectPropertyExpression(CObjectPropertyTermExpression* bottomObjectPropertyExp) {
				mBottomObjPropExpression = bottomObjectPropertyExp;
				return this;
			}

			COntologyBuildData* COntologyBuildData::setTopDataPropertyExpression(CDataPropertyTermExpression* dataPropertyExp) {
				mTopDataPropExpression = dataPropertyExp;
				return this;
			}

			COntologyBuildData* COntologyBuildData::setBottomDataPropertyExpression(CDataPropertyTermExpression* dataPropertyExp) {
				mBottomDataPropExpression = dataPropertyExp;
				return this;
			}




			CBUILDHASH<CExpressionHasher,CBuildExpression*>* COntologyBuildData::getStructuralExpressionBuildHash() {
				return mExpressionBuildHash;
			}

			CBUILDHASH<CStringRefStringHasher,CClassExpression*>* COntologyBuildData::getClassEntityBuildHash() {
				return mClassBuildHash;
			}

			CBUILDHASH<CStringRefStringHasher,CObjectPropertyExpression*>* COntologyBuildData::getObjectPropertyEntityBuildHash() {
				return mObjectPropertyBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher,CDataPropertyExpression*>* COntologyBuildData::getDataPropertyEntityBuildHash() {
				return mDataPropertyBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher,CDataLexicalValueExpression*>* COntologyBuildData::getDataLexicalValueBuildHash() {
				return mDataLexicalValueBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher,CNamedIndividualExpression*>* COntologyBuildData::getIndividualEntityBuildHash() {
				return mIndividualBuildHash;
			}


			CBUILDHASH<QPair<CStringRefStringHasher,CStringRefStringHasher>,CAnonymousIndividualExpression*>* COntologyBuildData::getAnonymousIndividualBuildHash() {
				return mAnoIndividualBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher,CDatatypeExpression*>* COntologyBuildData::getDatatypeIRIBuildHash() {
				return mDatatypeIRIDatatypeBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher,CDataFacetExpression*>* COntologyBuildData::getFacetIRIBuildHash() {
				return mFacetIRIFacetBuildHash;
			}

			
			CBUILDLIST<CBuildExpression*>* COntologyBuildData::getExpressionBuildListContainer() {
				return mExpressionBuildListContainer;
			}


			CBUILDHASH<CObjectPropertyTermExpression*,CObjectPropertyTermExpression*>* COntologyBuildData::getInverseObjectPropertyHash() {
				return mInverseObjectPropertyHash;
			}

			
			CBUILDLIST< QPair<CObjectPropertyTermExpression*,CObjectPropertyTermExpression*> >* COntologyBuildData::getInverseObjectPropertyList() {
				return mInverseObjectPropertyList;
			}


			CBUILDHASH<CObjectIndividualVariableExpression*,cint64>* COntologyBuildData::getIndividualVariableIDHash() {
				return mIndividualVariableIDHash;
			}

			CBUILDHASH<QPair<CStringRefStringHasher,cint64>,CObjectIndividualVariableExpression*>* COntologyBuildData::getNominalIndividualVariableBuildHash() {
				return mNominalIndividualVariableBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher, CIndividualVariableExpression*>* COntologyBuildData::getNamedIndividualVariableBuildHash() {
				return mNamedIndividualVariableBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher, CDataValueVariableExpression*>* COntologyBuildData::getDataValueVariableBuildHash() {
				return mDataValueVariableBuildHash;
			}


			CBUILDHASH<CStringRefStringHasher, CDataLiteralVariableExpression*>* COntologyBuildData::getDataLiteralVariableBuildHash() {
				return mDataLiteralVariableBuildHash;
			}

			CBUILDHASH<CStringRefStringHasher, CIndividualVariableExpression*>* COntologyBuildData::getAnonymousIndividualVariableBuildHash() {
				return mAnonymousIndividualVariableBuildHash;
			}



			CBUILDHASH<CStringRefStringHasher, CClassVariableExpression*>* COntologyBuildData::getClassVariableBuildHash() {
				return mClassVariableBuildHash;
			}

			CBUILDHASH<CStringRefStringHasher, CObjectPropertyVariableExpression*>* COntologyBuildData::getObjectPropertyVariableBuildHash() {
				return mObjectPropertyVariableBuildHash;
			}

			CBUILDHASH<CStringRefStringHasher, CDataPropertyVariableExpression*>* COntologyBuildData::getDataPropertyVariableBuildHash() {
				return mDataPropertyVariableBuildHash;
			}




			CBUILDSET<CClassTermExpression*>* COntologyBuildData::getBuildConceptSet() {
				return mBuildConceptSet;
			}

			CBUILDSET<CObjectPropertyTermExpression*>* COntologyBuildData::getBuildObjectRoleSet() {
				return mBuildObjectRoleSet;
			}

			CBUILDSET<CDataPropertyTermExpression*>* COntologyBuildData::getBuildDataRoleSet() {
				return mBuildDataRoleSet;
			}

			CBUILDSET<CDataRangeTermExpression*>* COntologyBuildData::getBuildDataRangeSet() {
				return mBuildDataRangesSet;
			}

			CBUILDSET<CDatatypeExpression*>* COntologyBuildData::getBuildDatatypeSet() {
				return mBuildDatatypeSet;
			}





			CBUILDSET<CIndividualTermExpression*>* COntologyBuildData::getBuildIndividualSet() {
				return mBuildIndividualSet;
			}


			CBUILDLIST<CClassTermExpression*>* COntologyBuildData::getBuildConceptList() {
				return mBuildConceptList;
			}

			CBUILDLIST<CObjectPropertyTermExpression*>* COntologyBuildData::getBuildObjectRoleList() {
				return mBuildObjectRoleList;
			}

			CBUILDLIST<CDataPropertyTermExpression*>* COntologyBuildData::getBuildDataRoleList() {
				return mBuildDataRoleList;
			}

			CBUILDLIST<CIndividualTermExpression*>* COntologyBuildData::getBuildIndividualList() {
				return mBuildIndividualList;
			}

			CBUILDLIST<CDataRangeTermExpression*>* COntologyBuildData::getBuildDataRangeList() {
				return mBuildDataRangesList;
			}

			CBUILDLIST<CDatatypeExpression*>* COntologyBuildData::getBuildDatatypeList() {
				return mBuildDatatypeList;
			}

			CBUILDLIST<CDataLexicalValueExpression*>* COntologyBuildData::getBuildDataLexicalValueList() {
				return mBuildDataLexicalValueList;
			}

			cint64 COntologyBuildData::getNextAxiomNumber(bool moveNext) {
				cint64 nextNumber = mAxiomNumber;
				if (moveNext) {
					++mAxiomNumber;
				}
				return nextNumber;
			}	

			COntologyBuildData* COntologyBuildData::setNextAxiomNumber(cint64 axiomNumber) {
				// another version can be copied from this data at the same time, an unchanged number is not written
				if (mAxiomNumber != axiomNumber) {
					mAxiomNumber = axiomNumber;
				}
				return this;
			}


			cint64 COntologyBuildData::getNextEntityNumber(bool moveNext) {
				cint64 nextNumber = mEntityNumber;
				if (moveNext) {
					++mEntityNumber;
				}
				return nextNumber;
			}	

			COntologyBuildData* COntologyBuildData::setNextEntityNumber(cint64 entityNumber) {
				mEntityNumber = entityNumber;
				return this;
			}



			COntologyBuildExpressionCounter* COntologyBuildData::getBuildExpressionCounter() {
				return &mExpressionCounter;
			}


		}; // end namespace Ontology

	}; // end namespace Reasoner

}; // end namespace Konclude
