#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class PlayerWarpEffectValueSetter : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PlayerWarpEffectValueSetter, ksys::act::ai::Action)
public:
    explicit PlayerWarpEffectValueSetter(const InitArg& arg);
    ~PlayerWarpEffectValueSetter() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

private:
    void updateEffectValue();

    /* 0x20 */ int* mChangeType_d{};
    /* 0x28 */ float* mSetFrame_d{};
    /* 0x30 */ ksys::Timer mTimer;
    /* 0x3c */ f32 mDuration{1.0f};
};
KSYS_CHECK_SIZE_NX150(PlayerWarpEffectValueSetter, 0x40);

}  // namespace uking::action
