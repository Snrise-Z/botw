#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class ActorLinkConstDataAccess;
}

namespace uking::action {

class GanonChemicalPillarAttack : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(GanonChemicalPillarAttack, ksys::act::ai::Action)
public:
    explicit GanonChemicalPillarAttack(const InitArg& arg);
    ~GanonChemicalPillarAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x20
    const int* mAttackPower_s{};
    // static_param at offset 0x28
    const int* mAtMinPower_s{};
    // static_param at offset 0x30
    const int* mAttackPowerForPlayer_s{};
    // static_param at offset 0x38
    const int* mPillarNum_s{};
    // static_param at offset 0x40
    const int* mPillarInterval_s{};
    // static_param at offset 0x48
    const float* mPillarOffset_s{};
    // static_param at offset 0x50
    const float* mAppearPosDist_s{};
    // static_param at offset 0x58
    const float* mAppearPosHeight_s{};
    // static_param at offset 0x60
    const float* mIgnitionInterval_s{};
    // static_param at offset 0x68
    const float* mPileScale_s{};
    // static_param at offset 0x70
    sead::SafeString mCreateActorName_s{};
    // static_param at offset 0x80
    sead::SafeString mASName_s{};
    // static_param at offset 0x90
    sead::SafeString mWaitASName_s{};
    // static_param at offset 0xa0
    sead::SafeString mCreatePileASName_s{};
    // dynamic_param at offset 0xb0
    sead::Vector3f* mTargetPos_d{};

private:
    static constexpr u32 NumIronPiles = 19;

    s32 getNextPileIndex();
    bool areAllPilesDone();
    void acquirePileActor(s32 index, ksys::act::ActorLinkConstDataAccess* accessor);

    /* 0xb8 */ bool mFirstFrame{};
    /* 0xb9 */ bool mPlacingPiles{};
    /* 0xba */ bool mPillarsTriggered{};
    /* 0xbc */ s32 mPlacedCount{};
    /* 0xc0 */ s32 mPillarIndex{};
    /* 0xc4 */ s32 mPillarCount{};
    /* 0xc8 */ s32 mGrabbedPileIndex{};
    /* 0xcc */ s32 mNearbyGrabbedPileIndex{};
    /* 0xd0 */ f32 mPillarTimer{};
    /* 0xd4 */ f32 mWaitTimer{};
    /* 0xd8 */ sead::Vector3f mInitialTargetPos;
    /* 0xe4 */ ksys::Timer mIgnitionTimer;
};
KSYS_CHECK_SIZE_NX150(GanonChemicalPillarAttack, 0xf0);

}  // namespace uking::action
