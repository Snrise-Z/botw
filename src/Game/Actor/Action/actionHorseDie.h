#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class HorseDie : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(HorseDie, ksys::act::ai::Action)
public:
    explicit HorseDie(const InitArg& arg);
    ~HorseDie() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    const s32* mDyingFrames_s{};
    const bool* mCheckIfStable_s{};
    sead::SafeString mASName_s{};
    f32 mDyingTimer = 0.0f;
    s32 mRagdollBlendWeightStateIdx = -1;
    f32 mInitialRagdollEventValue = 0.0f;
    bool mFirstFrame = true;
};
KSYS_CHECK_SIZE_NX150(HorseDie, 0x50);

}  // namespace uking::action
