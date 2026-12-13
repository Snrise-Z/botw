#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::behavior {

class AirWallCollisionSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(AirWallCollisionSpecify, ksys::act::ai::Behavior)
public:
    explicit AirWallCollisionSpecify(const InitArg& arg);

    void enter() override;
    void calc() override;
    void loadParams() override;

private:
    void setUpColBodyHitEntities(ksys::phys::RigidBody* body);
    void setUpColBodyGroundHit2Only(ksys::phys::RigidBody* body);

    /* 0x28 */ u8 _28[0x30];
};
KSYS_CHECK_SIZE_NX150(AirWallCollisionSpecify, 0x58);

}  // namespace uking::behavior
