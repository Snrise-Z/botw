#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NPCTalkBalloon : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCTalkBalloon, ksys::act::ai::Ai)
public:
    explicit NPCTalkBalloon(const InitArg& arg);
    ~NPCTalkBalloon() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    /// Switches to the "振り向く" child so that the actor turns towards the target position.
    void changeToTurnAroundChild();

protected:
    // static_param at offset 0x38
    const int* mDurationTime_s{};
    // static_param at offset 0x40
    const int* mDelayFrame_s{};
    // dynamic_param at offset 0x48
    sead::SafeString mMessageId_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    /// Set once the message balloon has been opened.
    bool mIsBalloonShown{};  // 0x60
    /// Counts down while the balloon is shown; how long the balloon stays on screen.
    ksys::Timer mDurationTimer{};  // 0x64
    /// Counts down before the balloon is opened.
    ksys::Timer mDelayTimer{};  // 0x70
    /// AS name passed to the "注目" child; empty means the default one ("Wait").
    sead::SafeString mAttentionASName{};  // 0x80
};
KSYS_CHECK_SIZE_NX150(NPCTalkBalloon, 0x90);

}  // namespace uking::ai
