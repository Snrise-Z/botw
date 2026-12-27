#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
class BaseProcLink;
}  // namespace ksys::act

namespace uking::action {

/// Returns whether the actor linked by @a link is a valid target for an arrow hit.
/// @a actor is unused by the original implementation.
bool isActorLinkValidArrowHitTarget(ksys::act::Actor* actor, ksys::act::BaseProcLink* link);

bool isArrowRelativeVelocityEnabled();

class ArrowShootMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ArrowShootMove, ksys::act::ai::Action)
public:
    explicit ArrowShootMove(const InitArg& arg);
    ~ArrowShootMove() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual f32 getStickOffset();
    virtual void updateMove();
    /// Checks whether the arrow hit something. On a hit, @a hit_pos, @a is_hit, @a hit_ground and
    /// @a out_velocity are filled in.
    virtual bool checkHit(sead::Vector3f* hit_pos, bool* is_hit, bool* hit_ground,
                          sead::Vector3f* out_velocity);
    virtual bool isSpecialHitActor(ksys::act::ActorLinkConstDataAccess* accessor);
    /// Handles a hit on an actor that @a isSpecialHitActor accepted. @a is_hit is cleared when the
    /// hit must not be treated as a real hit after all.
    virtual void onHitSpecialActor(bool* is_hit, ksys::act::ActorLinkConstDataAccess* accessor);
    virtual void updateVelocity();
    virtual void alignRotationToVelocity();
    virtual void calcAimDir(sead::Vector3f* out);
    virtual bool shouldStartFall();
    virtual f32 getRayCastExtraDist();
    virtual void onStick();

    /// Reinitialises the arrow's velocity and flight state from the dynamic parameters.
    void initShoot();

    // dynamic_param at offset 0x20
    bool* mIsShootByPlayer_d{};
    // dynamic_param at offset 0x28
    sead::Vector3f* mFirstSpeed_d{};
    // dynamic_param at offset 0x30
    float* mAccel_d{};
    // dynamic_param at offset 0x38
    float* mAimSpeed_d{};
    // dynamic_param at offset 0x40
    float* mFallAccel_d{};
    // dynamic_param at offset 0x48
    float* mFallAimSpeed_d{};
    // dynamic_param at offset 0x50
    float* mGravity_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x60
    float* mAtPoint_d{};
    // dynamic_param at offset 0x68
    float* mAtRange_d{};
    // dynamic_param at offset 0x70
    float* mAtImpulse_d{};
    // dynamic_param at offset 0x78
    float* mAtImpact_d{};
    // dynamic_param at offset 0x80
    sead::Vector3f* mRelativeVel_d{};
    // dynamic_param at offset 0x88
    int* mAtAttr_d{};
    // dynamic_param at offset 0x90
    int* mAtMinDamage_d{};
    // static_param at offset 0x98
    const float* mFallSpeedRatioByRange_s{};

    s32 mAtAttr{};
    f32 mAtPoint{};
    f32 mAtRange{};
    f32 mAtImpulse{};
    f32 mAtImpact{};
    // 0xb4: the arrow's flight speed
    ksys::VFRValue mSpeedVFR{0.0f};
    // 0xc0
    ksys::VFRVec3f mVecVFR;
    // 0xe4: the direction the arrow is aiming in
    sead::Vector3f mAimDir{0.0f, 0.0f, 0.0f};
    sead::Vector3f mTargetPos{0.0f, 0.0f, 0.0f};
    f32 mAccel{};
    f32 mAimSpeed{};
    sead::Vector3f mGravity{0.0f, 0.0f, 0.0f};
    sead::Vector3f mVelocity{0.0f, 0.0f, 0.0f};
    // 0x11c: the arrow's position when the shot was fired
    sead::Vector3f mShootPos{0.0f, 0.0f, 0.0f};
    sead::Vector3f mHitPos{0.0f, 0.0f, 0.0f};
    // 0x134
    u8 _134[4];
    // 0x138
    ksys::phys::RigidBody* mAttackRigidBody{};
    enum class FlightState : s8 {
        Launch = -1,
        Aiming,
        Falling,
    };
    FlightState mFlightState = FlightState::Launch;
    u8 _141[3];
    // 0x144
    s32 _144;
    // 0x148
    s16 _148;
    // 0x14a
    u8 _14a;
    u8 _14b[5];

private:
    void syncAttachedBodyToMainBody();
    void updateSpeed();
    void updateFallVelocity();
};
KSYS_CHECK_SIZE_NX150(ArrowShootMove, 0x150);

}  // namespace uking::action
