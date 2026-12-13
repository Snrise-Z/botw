#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

/// Only the parts of Bullet that are needed so far are modelled here.
class Bullet : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(Bullet, ksys::act::Actor)
public:
    /* 0x840 */ u8 _840[0x360];
    /* 0xba0 */ ksys::act::BaseProcLink mOwnerLink;
};

}  // namespace uking::act
