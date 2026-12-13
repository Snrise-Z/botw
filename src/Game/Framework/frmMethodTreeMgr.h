#pragma once

#include <basis/seadTypes.h>
#include <framework/seadMethodTree.h>
#include <hostio/seadHostIONode.h>
#include "Game/Framework/seadSingleScreenMethodTreeMgr.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The game's method tree manager. It extends the single-screen manager with the calc method
/// tree used by the app.
class MethodTreeMgr : public sead::SingleScreenMethodTreeMgr, public sead::hostio::Node {
    SEAD_RTTI_OVERRIDE(MethodTreeMgr, sead::SingleScreenMethodTreeMgr)

public:
    MethodTreeMgr();
    ~MethodTreeMgr() override;

    void attachMethod(s32 type, sead::MethodTreeNode* node) override;
    sead::MethodTreeNode* getRootMethodTreeNode(s32 type) override;

private:
    sead::MethodTreeNode* mRootCalc = nullptr;      // 0x478
    sead::MethodTreeNode* mSysCalc = nullptr;       // 0x480
    sead::MethodTreeNode* mAppCalc = nullptr;       // 0x488
    sead::MethodTreeNode* mRootDraw = nullptr;      // 0x490
    sead::MethodTreeNode* mSysDraw = nullptr;       // 0x498
    sead::MethodTreeNode* mAppDraw = nullptr;       // 0x4a0
    sead::MethodTreeNode* mAppDrawFinal = nullptr;  // 0x4a8
    sead::MethodTreeNode mPreCalcNode{&mCS};        // 0x4b0
    sead::MethodTreeNode mCalcNode{&mCS};           // 0x548
    sead::MethodTreeNode mPostCalcNode{&mCS};       // 0x5e0
    sead::MethodTreeNode mCalcDLNode{&mCS};         // 0x678
};
KSYS_CHECK_SIZE_NX150(MethodTreeMgr, 0x710);

}  // namespace uking
