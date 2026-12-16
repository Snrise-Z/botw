#pragma once

#include "Game/Actor/AI/aiAnimalRoam.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class AnimalRoamCheckWater : public AnimalRoam {
    SEAD_RTTI_OVERRIDE(AnimalRoamCheckWater, AnimalRoam)
public:
    explicit AnimalRoamCheckWater(const InitArg& arg);
    ~AnimalRoamCheckWater() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool requestMoveInDir(const sead::Vector3f* dir) override;
    bool shouldRequestMove() override;
    bool shouldStartMove() override;
    bool getMoveTargetPos(sead::Vector3f* out) override;

    /// Returns the distance between the water surface and the ground at @a pos, or 0 if there is
    /// no water at @a pos. @a ray_length is the length of the ground check ray.
    f32 getWaterOrGroundHeightAtPos(const sead::Vector3f& pos, f32 ray_length);

    // static_param at offset 0xf8
    const float* mWaterLevelLimitLower_s{};
    // static_param at offset 0x100
    const float* mWaterLevelLimitUpper_s{};

    // 0x108
    bool mIsTargetPosValid{};
    // 0x10c
    sead::Vector3f mTargetPos;
};

KSYS_CHECK_SIZE_NX150(AnimalRoamCheckWater, 0x118);

}  // namespace uking::ai
