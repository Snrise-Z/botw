#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

/// The physics user tag attached to an ObjBoardWoodTriangle board's "LodArea" rigid body. It
/// keeps track of the contact positions of everything that touches the board.
class ObjBoardWoodTriangleUserTag : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(ObjBoardWoodTriangleUserTag, ksys::act::PhysicsUserTag)
public:
    explicit ObjBoardWoodTriangleUserTag(ksys::act::Actor* actor);
    ~ObjBoardWoodTriangleUserTag() override;

    /// Water flow data copied from the board's rigid body when it touches water. AirOctaMgr
    /// derives the board velocity from it.
    /* 0x18 */ sead::Vector3f mWaterFlowDirection{sead::Vector3f::zero};
    /* 0x24 */ u8 _24[0x38];
    /* 0x5c */ f32 mWaterFlowRate{};
};
KSYS_CHECK_SIZE_NX150(ObjBoardWoodTriangleUserTag, 0x60);

}  // namespace uking::act
