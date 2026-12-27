#pragma once

#include "Game/Actor/actDynamicActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace ksys::map {
class RailMover;
}

namespace uking::act {

/// The Divine Beast boss "Remains".
/// Only the parts that are needed so far are modelled here.
class Remains : public DynamicActor {
    SEAD_RTTI_OVERRIDE(Remains, DynamicActor)
public:
    ksys::map::RailMover* mRailMover = nullptr;
    ksys::act::ActorParts mPartsActorList;
    ksys::act::Actor* mPartsOwner = this;
    bool mUpdatePhysicsTransformFromGrid = false;
    /// Set when the boss has to hard-set (snap) its physics transform on the next calc instead of
    /// moving normally; reset by Remains::snapPhysicsTransformToGrid after it has been consumed.
    bool mShouldSnapPhysicsTransform = true;
};
KSYS_CHECK_SIZE_NX150(Remains, 0xbc0);

}  // namespace uking::act
