#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::act {

class Enemy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Enemy, ksys::act::Actor)
public:
    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);

    /// Returns the enemy's parts actor list.
    ksys::act::ActorParts& getPartsActorList() { return mPartsActorList; }

private:
    /* 0x840 */ u8 _840[0x8e8];
    /* 0x1128 */ ksys::act::ActorParts mPartsActorList;
};

}  // namespace uking::act
