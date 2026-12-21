#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::phys {
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {
class AttackInfo;
}  // namespace uking::act

namespace uking::action {

class BeamMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(BeamMove, ksys::act::ai::Action)
public:
    explicit BeamMove(const InitArg& arg);
    ~BeamMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Returns whether the attack info says the hit was parried or reflected by a beam
    /// (AttackInfo::mFlags bits 1 and 3).
    virtual bool shouldReflect(const uking::act::AttackInfo* info);
    /// Reflects the beam away from the hit record in @a info.
    virtual void reflect(uking::act::AttackInfo* info);
    /// Returns whether the attack info says the hit was guarded (AttackInfo::mFlags bit 0).
    virtual bool shouldDeflect(const uking::act::AttackInfo* info);
    /// Writes the direction the beam is reflected towards into @a dir.
    virtual void getReflectDir(sead::Vector3f* dir);
    /// Stops the beam at @a pos and finishes the action.
    virtual void stopAtHitPos(const sead::Vector3f* pos);
    /// Returns the scale that is applied to the beam's speed when it is reflected.
    virtual f32 getReflectSpeedScale();
    /// Returns whether the beam was stopped at the hit position of the ray cast.
    virtual bool checkRayCastHitAndStop();
    /// Ray casts the segment the beam moves this frame; @a out receives the hit position.
    virtual bool rayCastMoveSegment(sead::Vector3f* out);
    /// Sets the movement direction and the speed of the beam from the actor's properties.
    virtual void initMoveDirAndSpeed();

    virtual s32 getAttackPower();
    virtual s32 getAttackPowerForPlayer();
    virtual u32 getAttackAttr();

    /// Applies the beam's direction and speed to the two beam bodies as linear velocity.
    void setBeamLinearVelocity();

    // static_param at offset 0x20
    const int* mAtMinDamage_s{};
    // static_param at offset 0x28
    const int* mShieldDamage_s{};
    // static_param at offset 0x30
    const float* mForceExplodeFrame_s{};
    // aitree_variable at offset 0x38
    bool* mIsReflectThrownBullet_a{};

    // 0x40: the direction the beam moves in
    sead::Vector3f mMoveDir{sead::Vector3f::zero};
    // 0x4c: how fast the beam moves
    f32 mSpeed{};

    // 0x50: the actor's main rigid body
    ksys::phys::RigidBody* mMainBody{};
    // 0x58: the "AtkBody" rigid body
    ksys::phys::RigidBody* mAtkBody{};
    // 0x60: the "AtkExplode" rigid body, if the actor has one
    ksys::phys::RigidBody* mExplodeBody{};
    // 0x68: whether the beam has been deflected by a hit
    bool mIsDeflected{};
    // 0x69: whether the beam has been reflected by a hit
    bool mIsReflected{};
    // 0x6a: whether the beam was already stopped at the hit position of the ray cast
    bool mStoppedAtHitPos{};
    // 0x6b: whether the explode body was already stopped
    mutable bool mExplodeBodyStopped{};
    // 0x6c: frame counter for the ForceExplodeFrame static parameter (no decompiled code reads it)
    u32 mForceExplodeFrame{};
};
KSYS_CHECK_SIZE_NX150(BeamMove, 0x70);

}  // namespace uking::action
