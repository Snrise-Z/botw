#pragma once

#include <prim/seadBitFlag.h>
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
    /* 0x1140 */ u8 _1140[0x168c - 0x1140];

public:
    /* 0x168c */ s32 mLife = 0;
    /* 0x1690 */ s32 mMaxLife = 0;

private:
    /* 0x1694 */ u8 _1694[0x1699 - 0x1694];

public:
    /* 0x1699 */ sead::BitFlag8 mFlags;
};

}  // namespace uking::act
