#pragma once

#include <math/seadQuat.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

/// The pose of an object that the Magnesis rune is grabbing: the object's position and the
/// half-extent of its bounding box, followed by its rotation.
class GrabbedPose {
public:
    /* 0x00 */ sead::Vector3f position{0.0f, 0.0f, 0.0f};
    /* 0x0c */ sead::Vector3f halfExtent{0.0f, 0.0f, 0.0f};
    /* 0x18 */ sead::Quatf rotation{0.0f, 0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(GrabbedPose, 0x28);

}  // namespace uking
