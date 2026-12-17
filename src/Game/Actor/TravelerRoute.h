#pragma once

#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The route an NPC travels along. It is built from the actor's `travelerRoute*` info and is also
/// used by the rail movement actions.
/// The class has not been fully decompiled yet; only the members that RoadNpcRestStationMgr touches
/// are modelled, the rest of the object is still an unnamed region.
class TravelerRoute {
public:
    TravelerRoute();
    virtual ~TravelerRoute() = default;

    /// Initialises the route from the actor info of @a actor_name.
    bool init(const sead::SafeString& actor_name);

    /// Initialises the route from the start position @a pos. Returns whether a route was built.
    bool initFromPos(const sead::Vector3f& pos);

    /// Returns whether a route was successfully built.
    bool isValid() const;

    /// The first point of the route. The accessor is inlined because the original
    /// calls it with the address of the member itself (see getGoalPos).
    const sead::Vector3f& getStartPos() const { return mStartPos; }

    /// The last point of the route. spawnNpcs (0x710065b340) passes the address of this member
    /// (the object's start + 0x30) straight to the trivial accessor at 0xeeb370, so it is stored
    /// here at that offset.
    const sead::Vector3f& getGoalPos() const { return mGoalPos; }

private:
    /* 0x08 */ sead::Vector3f mStartPos;
    /* 0x14 */ u8 _14[0x30 - 0x14];
    /* 0x30 */ sead::Vector3f mGoalPos;
    /* 0x3c */ u8 _3c[0x7b8 - 0x3c];
};
KSYS_CHECK_SIZE_NX150(TravelerRoute, 0x7b8);

}  // namespace uking
