#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class InstanceSet;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

class Swarm;
class SwarmUnitBase;

/// An attack or target body bound to a particular unit in the formation.
class SwarmBodyLink {
public:
    virtual ~SwarmBodyLink();

    /// The move and freeze routines operate on this object independently of the binding.
    /// A body without a unit follows the swarm's own transform.
    struct Motion {
        virtual ~Motion();

        Swarm* swarm{};
        SwarmUnitBase* unit{};
        /// Borrowed. The swarm releases the body through its physics instance during pre-delete.
        ksys::phys::RigidBody* body{};
    };

    /* 0x08 */ Motion mMotion;
};
KSYS_CHECK_SIZE_NX150(SwarmBodyLink::Motion, 0x20);
KSYS_CHECK_SIZE_NX150(SwarmBodyLink, 0x28);

void stopOrSyncSwarmBody(SwarmBodyLink::Motion* motion, bool stop);
void releaseSwarmUnitRigidBody(SwarmBodyLink* link, ksys::phys::InstanceSet* physics);
void attachSwarmBodyToUnit(SwarmBodyLink* link, SwarmUnitBase* unit);
void detachSwarmBodyFromUnit(SwarmBodyLink* link);

}  // namespace uking::act
