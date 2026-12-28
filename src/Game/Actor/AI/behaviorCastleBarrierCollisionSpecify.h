#pragma once

#include <prim/seadDelegate.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::behavior {

class CastleBarrierCollisionSpecify : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(CastleBarrierCollisionSpecify, ksys::act::ai::Behavior)
public:
    explicit CastleBarrierCollisionSpecify(const InitArg& arg);

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void leave() override;

private:
    void clearGroundHitMask(ksys::phys::RigidBody* body);

    // The AirWall borrows this delegate until leave().
    /* 0x28 */ sead::Delegate1<CastleBarrierCollisionSpecify, ksys::phys::RigidBody*> mDelegate;
};
KSYS_CHECK_SIZE_NX150(CastleBarrierCollisionSpecify, 0x48);

}  // namespace uking::behavior
