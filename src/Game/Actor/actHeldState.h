#pragma once

#include <basis/seadTypes.h>
#include <prim/seadTypedBitFlag.h>

namespace uking::act {

/// The carried (held) state of an actor that is picked up by another actor.
///
/// Only the parts that decompiled code needs so far are modelled here.
class HeldState {
public:
    /// The carried state of the actor.
    enum class CarriedState : s32 {
        /// The actor is held by its carrier.
        Held = 2,
    };

    /// Flags that control the contact point callback of the carried actor.
    enum class ContactPointFlag : u8 {
        /// A dynamic body is between the actor and its carrier.
        DynamicBodyBetweenCarrier = 1 << 0,
        /// Ignore moving trolleys; the dynamic body check is also skipped while this is set.
        IgnoreMovingTrolley = 1 << 1,
    };

    /// Flags of the carried actor's contact point callback.
    enum class ContactCallbackFlag : u8 {
        /// The contact point callback is registered on the actor's body.
        Registered = 1 << 2,
    };

    // HeldState is polymorphic, but none of its virtual functions have been decompiled yet, so
    // the virtual destructor is only there to model the vtable pointer.
    virtual ~HeldState() = default;

    // 0x008: not modelled yet.
    u8 _8[0x100 - 0x8];
    /// The actor's carried state; set by the setCarriedState*ImplMaybe helpers.
    /* 0x100 */ CarriedState mState{};
    // 0x104: not modelled yet.
    u8 _104[0x128 - 0x104];
    /// Set while the actor is thrown by the player; the "Lifted" AI forwards it to the
    /// "投擲" child as the "IsShootByPlayer" parameter.
    /* 0x128 */ bool mIsShootByPlayer{};
    /// Set while the carried throw target velocity is valid; read by
    /// getCarriedThrowTargetImpl, the Thrown action and the carried-data helpers.
    /* 0x129 */ bool mHasThrowTarget{};
    // 0x12a: not modelled yet.
    u8 _12a[0x1c0 - 0x12a];
    /// The carried actor's mass without the actor scale applied. CarriedDataConstraint records it
    /// the first time the actor is carried and reuses it afterwards, so that the scale is only
    /// ever undone once.
    /* 0x1c0 */ f32 mUnscaledMass{};
    // 0x1c4: not modelled yet.
    u8 _1c4[0x1d0 - 0x1c4];
    /// Flags used by the carried actor's contact point callback.
    /* 0x1d0 */ sead::TypedBitFlag<ContactPointFlag, u8> mContactPointFlags{};
    // 0x1d1: not modelled yet.
    u8 _1d1[0x1d8 - 0x1d1];
    /// Flags of the carried actor's contact point callback registration.
    /* 0x1d8 */ sead::TypedBitFlag<ContactCallbackFlag, u8> mContactCallbackFlags{};
};

}  // namespace uking::act
