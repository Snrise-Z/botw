#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class NPCTurnAction : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(NPCTurnAction, ksys::act::ai::Action)
public:
    explicit NPCTurnAction(const InitArg& arg);
    ~NPCTurnAction() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mTurnFrame_s{};
    // static_param at offset 0x28
    const bool* mIsIgnoreSameKey_s{};
    // static_param at offset 0x30
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};

private:
    /* 0x48 */ ksys::Timer mTurnTimer;
    /* 0x54 */ sead::Vector3f mTargetDir;
    /* 0x60 */ f32 mTurnAxisY = 0.0f;
    /* 0x64 */ f32 mTurnSpeed = 0.0f;
};
KSYS_CHECK_SIZE_NX150(NPCTurnAction, 0x68);

}  // namespace uking::action
