#pragma once

#include <math/seadVector.h>

#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// Convenience wrapper around a physics raycast body query.
class RayCastHelper {
public:
    explicit RayCastHelper(ksys::phys::GroundHit ground_hit);
    virtual ~RayCastHelper();

    virtual bool cast();

    void setStart(const sead::Vector3f& start);
    void setEnd(const sead::Vector3f& end);
    void getHitPosition(sead::Vector3f* position) const;
    void getHitNormal(sead::Vector3f* normal) const;

    void enableGroundLayers();
    void enableWaterLayer();
    void enableAimTargetLayers();
    void enableCharacterAndObjectLayers();
    void enableGroundTreeObjectLayers();
    void enableGroundTreeObjectWaterLayers();

private:
    /* 0x008 */ ksys::phys::RayCastBodyQuery mQuery;
    /* 0x0f0 */ sead::Vector3f mStart;
    /* 0x0fc */ sead::Vector3f mEnd;
};
KSYS_CHECK_SIZE_NX150(RayCastHelper, 0x108);

}  // namespace uking

namespace uking::act {

/// Casts a ray from @a start along @a dir for up to @a dist units and stores the ground hit
/// position in @a hit_pos. Returns whether the ray hit the ground.
bool raycastBgAlongDirMaybe(f32 dist, sead::Vector3f* hit_pos, const sead::Vector3f& start,
                            const sead::Vector3f& dir);

}  // namespace uking::act
