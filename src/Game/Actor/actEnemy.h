#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

class Enemy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Enemy, ksys::act::Actor)
public:
    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);
};

}  // namespace uking::act
