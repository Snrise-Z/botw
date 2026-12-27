#pragma once

#include <limits>
#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include "Game/Actor/Horse/AI/aiHorseRiddenByNPCBase.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class HorseRiddenByNPC : public HorseRiddenByNPCBase {
    SEAD_RTTI_OVERRIDE(HorseRiddenByNPC, HorseRiddenByNPCBase)
public:
    explicit HorseRiddenByNPC(const InitArg& arg);
    ~HorseRiddenByNPC() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void updateStateForDetectedActor(u32 state, const sead::Vector3f& pos,
                                     ksys::act::BaseProcLink* link) override;
    bool shouldIgnoreAwarenessSource(ksys::act::AwarenessSource* source,
                                     s32 sensor_index) const override;

    // static_param at offset 0x48
    const float* mNavMeshCharacterScaleAtPrecise_s{};

private:
    /* 0x50 */ sead::Vector3f mTargetPos{std::numeric_limits<f32>::quiet_NaN(),
                                         std::numeric_limits<f32>::quiet_NaN(),
                                         std::numeric_limits<f32>::quiet_NaN()};
    /* 0x5c */ f32 mDistanceKept = 0.0f;
    /* 0x60 */ f32 mSavedNavMeshCharacterScale = 0.0f;
    /* 0x64 */ f32 mSteeringOutputAvoidanceLerpRatio = 0.0f;
    /* 0x68 */ f32 mIgnorePlayerFrames = 0.0f;
    /// Borrowed from the current child's TargetActor parameter when interrupting a chase.
    /* 0x70 */ ksys::act::BaseProcLink* mTargetActor = nullptr;
    /* 0x78 */ sead::BitFlag8 mRideFlags;
};
KSYS_CHECK_SIZE_NX150(HorseRiddenByNPC, 0x80);

}  // namespace uking::ai
