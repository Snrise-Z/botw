#pragma once

#include "Game/Actor/Action/actionBeamNeckSpin.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class GuardianMiniNeckSpinBeam : public BeamNeckSpin {
    SEAD_RTTI_OVERRIDE(GuardianMiniNeckSpinBeam, BeamNeckSpin)
public:
    explicit GuardianMiniNeckSpinBeam(const InitArg& arg);
    ~GuardianMiniNeckSpinBeam() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

    const sead::SafeString& getBeamActorName() const override;
    const sead::SafeString& getBeamActorKey() const override;
    s32 getMaxLengthTime() const override;
    void updateNeckSpin() override;

protected:
    void calc_() override;

    // static_param at offset 0x178
    const int* mSpinNum_s{};
    // static_param at offset 0x180
    const int* mMaxLengthTime_s{};
    // static_param at offset 0x188
    const bool* mIsStraight_s{};

    /* 0x190 */ f32 mSpinAngle = 0.0f;
    /* 0x194 */ f32 mTargetSpinAngle = 0.0f;
    /* 0x198 */ f32 mInitialNeckAngleLR = 0.0f;
    /* 0x19c */ sead::Vector3f mBeamDir;
};
KSYS_CHECK_SIZE_NX150(GuardianMiniNeckSpinBeam, 0x1a8);

}  // namespace uking::action
