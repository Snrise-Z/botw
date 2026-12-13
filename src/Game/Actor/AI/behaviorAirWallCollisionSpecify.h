#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::behavior {

/// Replaces the collision setup of an AirWall so that it collides with the entities or the ground
/// hit types selected by the "AirWallCollision" map unit parameter.
class AirWallCollisionSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AirWallCollisionSpecify, ksys::act::ai::Behavior)
public:
    explicit AirWallCollisionSpecify(const InitArg& arg);

    void enter() override;
    void calc() override;
    void loadParams() override;

private:
    /// Makes the rigid body collide with every entity ground hit type except the player.
    void setUpColBodyHitEntities(ksys::phys::RigidBody* body);
    /// Makes the rigid body collide with NPCs only.
    void setUpColBodyGroundHit2Only(ksys::phys::RigidBody* body);

    /* 0x28 */ sead::Delegate1<AirWallCollisionSpecify, ksys::phys::RigidBody*> mDelegate;
    /// The value of mCollisionType_m that was applied to the AirWall.
    /* 0x48 */ s32 mAppliedCollisionType{};
    /* 0x50 */ const s32* mCollisionType_m{};
};
KSYS_CHECK_SIZE_NX150(AirWallCollisionSpecify, 0x58);

}  // namespace uking::behavior
