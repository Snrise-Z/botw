#pragma once

#include <prim/seadSafeString.h>

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// The route mover of a traveling NPC. It follows the NPC's traveler route and resolves the route
/// point entry points that the NPC's AI uses to pick its next action.
///
/// Only the parts that the traveler AI needs are modelled; the rest of the class has not been
/// decompiled yet.
class TravelerRouteMover {
public:
    /// @return whether the mover is currently following a rail.
    /// The body (0x7100eebb74) has not been decompiled yet; only its signature is known.
    bool hasRail() const;

    /// Returns the entry point name of the route point the NPC is currently on.
    /// The body (0x7100eeee88) has not been decompiled yet; only its signature is known.
    const char* getEntryPointName(ksys::act::Actor* actor) const;
};

}  // namespace uking::act
