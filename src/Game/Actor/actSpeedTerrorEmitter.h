#pragma once

#include <basis/seadTypes.h>
#include <prim/seadBitFlag.h>

#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::act {

/// Emits the actor's "speed terror": the terror level and radius of the emitted terror depend on
/// the actor's speed while Flag::UseSpeedTerror is set.
///
/// Only the members needed so far are modelled here.
class SpeedTerrorEmitter {
public:
    /// Behaviour flags.
    enum Flag : u8 {
        /// Use the speed-based terror level and radius; set by the SnowBallNormal AI when the
        /// actor's lift state is reset.
        UseSpeedTerror = 1 << 0,
    };
    // None of the emitter's virtual functions have been decompiled yet, so the virtual destructor
    // is only there to model the vtable pointer.
    virtual ~SpeedTerrorEmitter() = default;

    // 0x008: not modelled yet (the actor, the terror object and the radius).
    u8 _8[0x14];
    /// See #Flag.
    /* 0x1c */ sead::BitFlag8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(SpeedTerrorEmitter, 0x20);

/// @return the speed terror emitter of @a actor, or nullptr if @a actor does not have one.
/// The body (0x710073dc28) has not been decompiled yet; only its signature is known.
SpeedTerrorEmitter* getSpeedTerrorEmitter(ksys::act::Actor* actor);

}  // namespace uking::act
