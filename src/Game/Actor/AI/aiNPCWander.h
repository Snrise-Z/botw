#pragma once

#include "Game/Actor/AI/aiNPCScheduleMove.h"
#include "KingSystem/Map/mapRailMover.h"

namespace uking::act {
class NPC;
}

namespace uking::ai {

class NPCWander : public NPCScheduleMove {
    SEAD_RTTI_OVERRIDE(NPCWander, NPCScheduleMove)
public:
    explicit NPCWander(const InitArg& arg);
    ~NPCWander() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    ksys::map::Rail* getWanderRail() const;
    bool processPassedRailPoints(f32 start, f32 end, f32 direction, bool closed);
    void setWeaponHoldASKeyString(bool moving, bool rain_shelter);
    void updateRainShelterDestination();
    void changeToMove();
    void changeToMoveToRainShelter();
    const sead::Vector3f& getMoveTarget() const;
    sead::SafeString getMoveASName() const;
    void setWeatherEmotion();
    bool advanceRailAndReverseAtEnd();
    void changeToTurnToFace();
    void changeToRainShelter();
    void changeToMoveToRailPoint();
    void approachRailPoint(s32 index);
    void waitForFrames(ksys::act::ai::InlineParamPack& params);
    void waitForAS(ksys::act::ai::InlineParamPack& params);
    void getUp();
    void setRainShelterTarget();
    f32 getHorizontalDistanceToTarget() const;

    // static_param at offset 0x78
    const float* mRainWaitTime_s{};
    // static_param at offset 0x80
    const float* mGoalDistance_s{};
    // static_param at offset 0x88
    const float* mRailUpdateDistRate_s{};
    // static_param at offset 0x90
    sead::SafeString mRainDestination_s{};
    // static_param at offset 0xa0
    sead::SafeString mNormalASKeyName_s{};
    // static_param at offset 0xb0
    sead::SafeString mRainASKeyName_s{};
    // static_param at offset 0xc0
    sead::SafeString mRailUniqueName_s{};
    // dynamic_param at offset 0xd0
    bool* mIsPathRest_d{};

    act::NPC* mNPC = nullptr;
    bool mIsRaining = false;
    bool mHasRainDestination = false;
    bool mPlayMoveEndOnApproach = false;
    bool mPendingMoveASUpdate = false;
    ksys::map::RailMover* mRailMover = nullptr;
    sead::SafeString mMoveASKeyName;
    sead::SafeString mWaitASKeyName;
    f32 mWaitFrame = -1.0f;
    sead::Vector3f mTargetPos;
    sead::Vector3f mTargetRot;
};
KSYS_CHECK_SIZE_NX150(NPCWander, 0x130);

}  // namespace uking::ai
