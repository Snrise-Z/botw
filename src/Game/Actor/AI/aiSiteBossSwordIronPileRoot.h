#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Effect/eftXLinkEffect.h"
#include "KingSystem/System/Timer.h"

namespace ksys {
class Message;
}

namespace uking::ai {

class SiteBossSwordIronPileRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SiteBossSwordIronPileRoot, ksys::act::ai::Ai)
public:
    explicit SiteBossSwordIronPileRoot(const InitArg& arg);
    ~SiteBossSwordIronPileRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

    /// Places the linked actor at this actor's transform.
    void placeLinkedActorAtSelf();
    /// Integrates the falling body's pose towards the rough terrain.
    void updateRigidBodyPose();
    /// Writes the contact point closest to this actor to @a out.
    bool getNearestContactPoint(sead::Vector3f* out);

    // static_param at offset 0x38
    const float* mFallWaitCount_s{};
    // static_param at offset 0x40
    const float* mFallSpeed_s{};
    // static_param at offset 0x48
    const float* mSlopeRate_s{};
    // map_unit_param at offset 0x50
    const int* mAddAtkPower_m{};
    // map_unit_param at offset 0x58
    const int* mAttackPower_m{};
    // map_unit_param at offset 0x60
    const int* mAttackPowerForPlayer_m{};
    // map_unit_param at offset 0x68
    const int* mAtMinDamage_m{};
    // map_unit_param at offset 0x70
    sead::SafeString mActorName_m{};

    /* 0x80 */ bool mDisappearRequested{};
    /* 0x81 */ bool mPlaceRequested{};
    /* 0x82 */ bool mIsPlaced{};
    /* 0x84 */ f32 mFallSpeed{};
    /* 0x88 */ f32 mFallAngle{};
    /* 0x8c */ ksys::Timer mWaitTimer;
    /* 0x98 */ ksys::Timer _98;  // never referenced by decompiled code
    /* 0xa4 */ ksys::Timer mMagneGrabTimer;
    /* 0xb0 */ ksys::act::BaseProcLink mLinkedActorLink;
    /* 0xc0 */ eft::Effect mEffect{};
};
KSYS_CHECK_SIZE_NX150(SiteBossSwordIronPileRoot, 0xe0);

}  // namespace uking::ai
