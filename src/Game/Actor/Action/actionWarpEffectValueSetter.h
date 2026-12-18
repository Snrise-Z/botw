#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class WarpEffectValueSetter : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(WarpEffectValueSetter, ksys::act::ai::Action)
public:
    explicit WarpEffectValueSetter(const InitArg& arg);
    ~WarpEffectValueSetter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mChangeType_d{};
    // dynamic_param at offset 0x28
    float* mSetFrame_d{};
    // 0x30: counts down over mDuration frames
    ksys::Timer mTimer;
    // 0x3c: number of frames the effect takes
    f32 mDuration{1.0f};
};
KSYS_CHECK_SIZE_NX150(WarpEffectValueSetter, 0x40);

}  // namespace uking::action
