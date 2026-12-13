#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The route an NPC travels along. It is built from the actor's `travelerRoute*` info and is also
/// used by the rail movement actions.
///
/// The class has not been decompiled yet; only the methods used by its callers and its size
/// (taken from the constructor at 0x7100eec734) are known.
class TravelerRoute {
public:
    TravelerRoute();
    virtual ~TravelerRoute() = default;

    /// Initialises the route from the actor info of @a actor_name.
    bool init(const sead::SafeString& actor_name);

    /// Returns whether a route was successfully built.
    bool isValid() const;

    const sead::Vector3f& getStartPos() const;
    const sead::Vector3f& getGoalPos() const;

private:
    u8 _08[0x7b8 - sizeof(void*)];
};
KSYS_CHECK_SIZE_NX150(TravelerRoute, 0x7b8);

}  // namespace uking
