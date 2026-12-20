#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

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
    const float* mWaitTime_s{};

    // 0x28
    ksys::Timer mTimer;
    // 0x34
    f32 _34{};  ///< Cleared in the constructor and enter_; not read yet.
};
KSYS_CHECK_SIZE_NX150(DemoKokkoAngry, 0x38);

}  // namespace uking::action
