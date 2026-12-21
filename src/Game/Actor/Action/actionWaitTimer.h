#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class WaitTimer : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WaitTimer, ksys::act::ai::Action)
public:
    explicit WaitTimer(const InitArg& arg);
    ~WaitTimer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;

    // static_param at offset 0x20
    const int* mWaitFrame_s{};
    // 0x28
    f32 mTimer{};
};
KSYS_CHECK_SIZE_NX150(WaitTimer, 0x30);

}  // namespace uking::action
