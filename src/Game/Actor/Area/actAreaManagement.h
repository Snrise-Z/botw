#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Actor that manages the actors placed in an area (spawning them and tracking their state).
// TODO: incomplete. Only the members used so far are declared.
class AreaManagement : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaManagement, ksys::act::Actor)
public:
    // 0x83c
    u32 _83c;
    // 0x840
    u8 _840;
    // 0x841
    u8 _841;
    // 0x842
    u8 _842;
    /// Set once the actor's spawn job has run.
    // 0x843
    bool mIsSpawned;
};
KSYS_CHECK_SIZE_NX150(AreaManagement, 0x848);

}  // namespace uking::act
