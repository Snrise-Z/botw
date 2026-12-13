#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace ksys::act {
class ActorParts;
}

namespace uking::act {

class Enemy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Enemy, ksys::act::Actor)
public:
    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);

    /// Returns the list of parts actors owned by this enemy (offset 0x1128).
    ksys::act::ActorParts& getPartsActorList() {
        return *reinterpret_cast<ksys::act::ActorParts*>(reinterpret_cast<u8*>(this) + 0x1128);
    }
};

}  // namespace uking::act
