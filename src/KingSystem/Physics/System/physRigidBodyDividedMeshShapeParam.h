#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Physics/System/physGridVec2i.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::tera {
class System;
}

namespace ksys::phys {

/// Parameters used to create a RigidBodyDividedMeshShapeMgr.
class RigidBodyDividedMeshShapeParam {
public:
    sead::FixedSafeString<256> name;            // 0x00
    s32 size_x = 0;                             // 0x118
    s32 size_y = 0;                             // 0x11c
    GridVec2i origin;                           // 0x120
    GridVec2i cell_size;                        // 0x128
    sead::Vector3f position;                    // 0x130
    ksys::tera::System* tera_system = nullptr;  // 0x140
};
KSYS_CHECK_SIZE_NX150(RigidBodyDividedMeshShapeParam, 0x148);

}  // namespace ksys::phys
