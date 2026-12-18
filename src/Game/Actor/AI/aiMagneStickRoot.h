#pragma once

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::ai {

class MagneStickRoot : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(MagneStickRoot, ksys::act::ai::Ai)
public:
    explicit MagneStickRoot(const InitArg& arg);
    ~MagneStickRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /* 0x38 */ u32 _38{};
    u8 _3c[4];
    // static_param at offset 0x40
    const float* mDefaultConnectionDistance_s{};
    // static_param at offset 0x48
    const float* mCollideRadiusFactor_s{};
    // map_unit_param at offset 0x50
    const float* mCollideRadius_m{};
    // map_unit_param at offset 0x58
    const bool* mJoinSystemGroup_m{};
    // map_unit_param at offset 0x60
    const bool* mRegistFromBeginning_m{};
    // map_unit_param at offset 0x68
    const bool* mIgnoreObstacle_m{};
    // aitree_variable at offset 0x70
    bool* mIsTargetFixedAcceptor_a{};
    // The fields below are used by the methods of MagneStickRoot, which have not been decompiled.
    /* 0x78 */ u8 _78{};
    /// Cached copy of *mIsTargetFixedAcceptor_a.
    /* 0x79 */ bool mIsTargetFixedAcceptor{};
    /* 0x7a */ u8 _7a[2]{};
    /* 0x7c */ u32 _7c{};
    /// Maximum linear velocity of the actor's main body.
    /* 0x80 */ f32 mMaxLinearVelocity{};
    /// Maximum angular velocity of the actor's main body.
    /* 0x84 */ f32 mMaxAngularVelocity{};
    /// Height of the actor's main body.
    /* 0x88 */ f32 mBodyHeight{sead::Mathf::maxNumber()};
    /* 0x8c */ ksys::Timer mTimer;
    /// The body used to detect the acceptor.
    /* 0x98 */ ksys::phys::RigidBody* mSensorBody{};
};
KSYS_CHECK_SIZE_NX150(MagneStickRoot, 0xa0);

}  // namespace uking::ai
