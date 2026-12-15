#pragma once

#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class TreasureBoxBurnedOut : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(TreasureBoxBurnedOut, ksys::act::ai::Action)
public:
    explicit TreasureBoxBurnedOut(const InitArg& arg);
    ~TreasureBoxBurnedOut() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    void spawnDropActor();

    // 0x20
    ksys::act::BaseProcHandle mProcHandle;
    // 0x30
    ksys::act::BaseProcLink mProcLink;
    // aitree_variable at offset 0x40
    bool* mIsOpenTreasureBox_a{};
    // aitree_variable at offset 0x48
    sead::SafeString* mDropActorName_a{};
    // aitree_variable at offset 0x50
    void* mSharpWeaponAddParam_a{};
    // 0x58
    sead::Matrix34f mMtx = sead::Matrix34f::ident;
};
KSYS_CHECK_SIZE_NX150(TreasureBoxBurnedOut, 0x88);

}  // namespace uking::action
