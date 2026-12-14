#pragma once

#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class KeepBackSelect : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(KeepBackSelect, ksys::act::ai::Ai)
public:
    explicit KeepBackSelect(const InitArg& arg);
    ~KeepBackSelect() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    /// @returns whether the enemy target lies outside the cone of `BackAngle` around the front
    /// axis, measured from the bone (or actor) position.
    bool isTargetOutsideFrontCone();

    // static_param at offset 0x38
    const int* mKeepTime_s{};
    // static_param at offset 0x40
    const int* mBaseAxis_s{};
    // static_param at offset 0x48
    const float* mBackAngle_s{};
    // static_param at offset 0x50
    const bool* mXZOnly_s{};
    // static_param at offset 0x58
    sead::SafeString mNodeName_s{};
    // static_param at offset 0x68
    const sead::Vector3f* mLocalOffset_s{};
    // 0x70
    gsys::BoneAccessKeyEx mBoneKey;
    // 0xa8
    f32 mTimer{};
    // 0xac
    s32 mKeepTimeMin{};
    // 0xb0
    s32 mKeepTimeMax{};
};

KSYS_CHECK_SIZE_NX150(KeepBackSelect, 0xb8);

}  // namespace uking::ai
