#pragma once

#include "Game/Actor/Action/actionStopBase.h"
#include "Game/Actor/actAITreeVariableBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class Freeze : public StopBase {
    SEAD_RTTI_OVERRIDE(Freeze, StopBase)
public:
    explicit Freeze(const InitArg& arg);
    ~Freeze() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // Fields not decompiled yet (a CCAccessor and the remaining members up to 0x40).
    u8 _30[0x10];

    // static_param at offset 0x40
    sead::SafeString mTransBoneKey_s{};
    // static_param at offset 0x50
    const bool* mIsChangeInAir_s{};
    // aitree_variable at offset 0x58
    bool* mIsKeepFreeze_a{};
    // aitree_variable at offset 0x60
    void* mCRBOffsetUnit_a{};
    /// Handle to the AI tree variable above, resolved by init_ (see acquireCRBOffsetUnit).
    /* 0x68 */ uking::AITreeVariableBase** mCRBOffsetUnit{};

    // Fields not decompiled yet (the remaining members up to 0x78).
    u8 _70[0x8];
};
KSYS_CHECK_SIZE_NX150(Freeze, 0x78);

}  // namespace uking::action
