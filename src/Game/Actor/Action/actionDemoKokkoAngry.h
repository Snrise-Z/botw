#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

/// Plays the Kokko's angry animation: it stops the Kokko, sets a bit of the Kokko's interest target
/// flags, raises the Kokko_Event_Running game flag and re-enables the Kokko background music. The
/// action finishes once the wait time has elapsed and the animation has ended.
class DemoKokkoAngry : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DemoKokkoAngry, ksys::act::ai::Action)
public:
    explicit DemoKokkoAngry(const InitArg& arg);
    ~DemoKokkoAngry() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    /// How long the Kokko stays angry, in seconds (the "WaitTime" parameter).
    const float* mWaitTime_s{};

    /// Counts down from the wait time to zero.
    ksys::Timer mTimer;  // 0x28

    /// Four bytes that no function in the binary reads: the constructor and enter_() only zero
    /// them. Their purpose is unknown, so they are left unnamed; they keep the class size at 0x38.
    f32 _34{};  // 0x34
};
KSYS_CHECK_SIZE_NX150(DemoKokkoAngry, 0x38);

}  // namespace uking::action
