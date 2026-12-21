#pragma once

#include <basis/seadTypes.h>
#include <math/seadVectorFwd.h>
#include "KingSystem/Utils/seadSegment.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

struct Geometry {
    static f32 calcSquaredDistancePointToSegment(const Vector3f& point,
                                                 const Segment<Vector3f>& segment, f32* t);
    static f32 calcSquaredDistanceSegmentToSegment(const Segment<Vector3f>& segment1,
                                                   const Segment<Vector3f>& segment2, f32* t1,
                                                   f32* t2);
};

}  // namespace sead
