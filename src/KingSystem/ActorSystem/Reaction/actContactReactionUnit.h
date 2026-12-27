#pragma once

#include <math/seadVector.h>
#include <prim/seadBitFlag.h>
#include <xlink2/xlink2HandleSLink.h>
#include "KingSystem/ActorSystem/Reaction/actContactReactionUnitBaseMaybe.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::reaction {

/// A single contact reaction unit: the material and state that an actor uses when it
/// comes into contact with something.
class ContactReactionUnit : public ContactReactionUnitBaseMaybe {
    SEAD_RTTI_OVERRIDE(ContactReactionUnit, ContactReactionUnitBaseMaybe)
public:
    explicit ContactReactionUnit(const CreateArg& arg);
    ~ContactReactionUnit() override;

    /// Restarts the field reaction countdown (0x7100ebbd04).
    void startFieldReaction();

    /// Sets the rail state that the unit forwards to the actor's XLink user instance as
    /// property 24 while it is updated. Only used by rail-following AIs (TrolleyOnRail).
    /// The body (0x7100ebbce4) has not been decompiled yet; only its signature is known.
    void setOnRail(bool is_on_rail);

    u16 getCalcCount() const { return mCalcCount; }

private:
    /* 0x14 */ f32 mLastReactionTime = 0.0f;
    /* 0x18 */ f32 mLastContactTime = 0.0f;
    /// Sound link handles for the reactions this unit can emit.
    /* 0x20 */ xlink2::HandleSLink mSLinkHandles[2];
    /// Linear velocity of the actor's main rigid body, refreshed every calc.
    /* 0x40 */ sead::Vector3f mLinearVelocity = sead::Vector3f::zero;
    /// Saved before mLinearVelocity is refreshed, so it holds the previous frame's velocity.
    /* 0x4c */ sead::Vector3f mLastLinearVelocity = sead::Vector3f::zero;
    /* 0x58 */ phys::MaterialMask mMaterialMask;
    /* 0x70 */ f32 mReactionSpeed = 0.0f;
    /* 0x74 */ f32 mLastImpulse = 0.0f;
    /* 0x78 */ u16 mReactionLevel = 0;
    /// Incremented on every calc(); SLink waits for two updates before applying the actor's mode.
    /* 0x7a */ u16 mCalcCount = 0;
    /// Contact layers this unit has reacted to. The low bits are internal state.
    /* 0x7c */ u32 mContactLayers[3] = {};
    /* 0x88 */ sead::BitFlag16 mFlags;

public:
    /// Per-actor reaction state that actors such as the motorcycle toggle directly.
    /* 0x8a */ u8 mReactionFlags = 0;
    /* 0x8b */ s8 mDamageReactionTimer = 0;
    /* 0x8c */ s8 mDamageReactionResult = 0;
    /* 0x8d */ s8 mReactionResult = 0;
    /* 0x8e */ s8 mHitReactionState = 0;
    /* 0x8f */ s8 mFieldReactionState = 0;
    /* 0x90 */ s8 mFieldReactionTimer = 0;

private:
    /// Bitmask of the contact layers that have been contacted at least once.
    /* 0x94 */ u32 mContactLayerBits = 0;
    /* 0x98 */ f32 mLastLinearSpeed = 0.0f;
    /* 0x9c */ f32 mLastAngularSpeed = 0.0f;
    /* 0xa0 */ f32 mMaxLinearSpeed = 0.0f;
    /* 0xa4 */ f32 mMaxAngularSpeed = 0.0f;
};
KSYS_CHECK_SIZE_NX150(ContactReactionUnit, 0xa8);

}  // namespace ksys::reaction
