#include "Game/Framework/frmMethodTreeMgr.h"

namespace uking {

// NON_MATCHING: sead::MethodTreeNode's constructor from the sead headers calls setPauseFlag(),
// which locks and unlocks the node's critical section; the original constructor only stores the
// pause flag directly, so the four member nodes are built with extra lock/unlock work.
MethodTreeMgr::MethodTreeMgr() {
    // Fetch the nodes that the base class set up; the base implementation is called explicitly
    // because this class overrides getRootMethodTreeNode().
    mAppCalc = sead::SingleScreenMethodTreeMgr::getRootMethodTreeNode(1);

    mSysCalc = sead::SingleScreenMethodTreeMgr::getRootMethodTreeNode(0);
    if (mSysCalc) {
        auto* parent = mSysCalc->parent();
        if (parent)
            mRootCalc = parent->value();
    }

    mSysDraw = sead::SingleScreenMethodTreeMgr::getRootMethodTreeNode(2);
    mAppDraw = sead::SingleScreenMethodTreeMgr::getRootMethodTreeNode(3);

    mAppDrawFinal = sead::SingleScreenMethodTreeMgr::getRootMethodTreeNode(4);
    if (mAppDrawFinal) {
        auto* parent = mAppDrawFinal->parent();
        if (parent)
            mRootDraw = parent->value();
    }

    mRootCalc->setName("#===RootCalc===#");
    if (mSysCalc)
        mSysCalc->setName("#===SysCalc===#");
    mAppCalc->setName("#===AppCalc===#");
    if (mRootDraw)
        mRootDraw->setName("#===RootDraw===#");
    mSysDraw->setName("#---SysDraw---#");
    mAppDraw->setName("#---AppDraw---#");
    if (mAppDrawFinal)
        mAppDrawFinal->setName("#---AppDrawFinal---#");

    mPreCalcNode.setName("#---PreCalc---#");
    mCalcNode.setName("#---Calc---#");
    mPostCalcNode.setName("#---PostCalc---#");
    mCalcDLNode.setName("#---CalcDL---#");

    mAppCalc->pushBackChild(&mPreCalcNode);
    mAppCalc->pushBackChild(&mCalcNode);
    mAppCalc->pushBackChild(&mPostCalcNode);
    mAppCalc->pushBackChild(&mCalcDLNode);

    mPreCalcNode.setPauseFlag(sead::MethodTreeNode::cPause_None);
    mCalcNode.setPauseFlag(sead::MethodTreeNode::cPause_None);
    mPostCalcNode.setPauseFlag(sead::MethodTreeNode::cPause_None);
    mCalcDLNode.setPauseFlag(sead::MethodTreeNode::cPause_None);
}

MethodTreeMgr::~MethodTreeMgr() = default;

void MethodTreeMgr::attachMethod(s32 type, sead::MethodTreeNode* node) {
    switch (type) {
    case 0:
        mSysCalc->pushBackChild(node);
        break;
    case 1:
    case 6:
        mCalcNode.pushBackChild(node);
        break;
    case 2:
        mSysDraw->pushFrontChild(node);
        break;
    case 3:
        mAppDraw->pushFrontChild(node);
        break;
    case 4:
        mAppDrawFinal->pushFrontChild(node);
        break;
    case 5:
        mPreCalcNode.pushBackChild(node);
        break;
    case 7:
        mPostCalcNode.pushBackChild(node);
        break;
    case 8:
        mCalcDLNode.pushBackChild(node);
        break;
    default:
        break;
    }
}

sead::MethodTreeNode* MethodTreeMgr::getRootMethodTreeNode(s32 type) {
    switch (type) {
    case 0:
        return mSysCalc;
    case 1:
    case 6:
        return &mCalcNode;
    case 2:
        return mSysDraw;
    case 3:
        return mAppDraw;
    case 4:
        return mAppDrawFinal;
    case 5:
        return &mPreCalcNode;
    case 7:
        return &mPostCalcNode;
    case 8:
        return &mCalcDLNode;
    default:
        return nullptr;
    }
}

}  // namespace uking
