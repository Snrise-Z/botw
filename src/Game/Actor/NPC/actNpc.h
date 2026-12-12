#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

/// NPC actor.
/// TODO: incomplete. Only the members needed so far are declared, and the intermediate
/// NPCBase base class is not decompiled yet.
class NPC : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(NPC, ksys::act::Actor)
private:
    // Actor's trailing padding is reused by the derived class, so this region starts at 0x83c.
    u8 _83c[0x438];  // 0x83c

public:
    /// The NPC's current terror level.
    s32 mTerrorLevel;  // 0xc74

private:
    u8 _c78[0x1200 - 0xc78];  // 0xc78
};
KSYS_CHECK_SIZE_NX150(NPC, 0x1200);

}  // namespace uking::act
