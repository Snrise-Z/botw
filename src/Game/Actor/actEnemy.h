#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::act {

class Enemy : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Enemy, ksys::act::Actor)
public:
    static bool testEnemyFlagsMaybe(const ksys::act::ActorLinkConstDataAccess& accessor, int flags);

private:
    /* 0x83c */ u8 _83c[0xe50];

public:
    /* 0x168c */ s32 mLife = 0;
    /* 0x1690 */ s32 mMaxLife = 0;

private:
    /* 0x1694 */ u8 _1694[0x1699 - 0x1694];

public:
    /* 0x1699 */ sead::BitFlag8 mFlags;
};

}  // namespace uking::act
