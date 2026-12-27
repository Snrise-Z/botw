#pragma once

#include "Game/Actor/Action/actionRandomMoveAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::act {
class NPC;
}

namespace uking::action {

class NPCEscape : public RandomMoveAction {
    SEAD_RTTI_OVERRIDE(NPCEscape, RandomMoveAction)
public:
    explicit NPCEscape(const InitArg& arg);
    ~NPCEscape() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    s32 collectTargetPosCandidates(TargetPosCandidateList* list,
                                   ksys::phys::NavMeshCharacter* nav_mesh) override;

    // static_param at offset 0x38
    const int* mWallHitTime_s{};
    // static_param at offset 0x40
    const int* mStopTime_s{};
    // static_param at offset 0x48
    const float* mMaxDistance_s{};
    // static_param at offset 0x50
    const float* mMinDistance_s{};
    // static_param at offset 0x58
    const float* mAngularRange_s{};
    // static_param at offset 0x60
    const float* mVerticalEscapeSpeed_s{};
    // static_param at offset 0x68
    const bool* mIsTurnToTargetPos_s{};
    // static_param at offset 0x70
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x88
    sead::Vector3f* mTargetVel_d{};

    /* 0x90 */ sead::Vector3f mStartPos = sead::Vector3f::zero;
    /* 0x9c */ sead::Vector3f mEscapePos = sead::Vector3f::zero;
    /* 0xa8 */ act::NPC* mNPC = nullptr;
    /* 0xb0 */ ksys::Timer mEscapeTimer;

    // map_unit_param at offset 0xc0
    const float* mTerritoryArea_m{};

private:
    bool pickRandomEscapePoint(const sead::Vector3f& direction, f32 distance, f32 angular_range);
    void updateSwimFormAndPlayAS();
};
KSYS_CHECK_SIZE_NX150(NPCEscape, 0xc8);

}  // namespace uking::action
