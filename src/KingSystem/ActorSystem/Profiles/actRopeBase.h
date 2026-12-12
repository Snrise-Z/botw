#pragma once

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/physDefines.h"

namespace ksys::act {

// TODO
class RopeBase : public Actor {
    SEAD_RTTI_OVERRIDE(RopeBase, Actor)

public:
    void enableContactLayer(phys::ContactLayer layer);
};

}  // namespace ksys::act
