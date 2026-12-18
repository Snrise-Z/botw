#pragma once

#include <basis/seadTypes.h>

namespace uking::act {

/// The carried (held) state of an actor that is picked up by another actor.
///
/// Only the parts that decompiled code needs so far are modelled here.
class HeldState {
public:
    // HeldState is polymorphic, but none of its virtual functions have been decompiled yet, so
    // the virtual destructor is only there to model the vtable pointer.
    virtual ~HeldState() = default;

    // 0x008: not modelled yet.
    u8 _8[0x128 - 0x8];
    /// Set while the actor is thrown by the player; the "Lifted" AI forwards it to the
    /// "投擲" child as the "IsShootByPlayer" parameter.
    /* 0x128 */ bool mIsShootByPlayer{};
};

}  // namespace uking::act
