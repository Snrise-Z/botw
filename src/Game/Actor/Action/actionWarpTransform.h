#pragma once

#include <math/seadMatrix.h>
#include <math/seadQuat.h>
#include <math/seadVector.h>

namespace uking::action {

/// Rotate the warp frame from the positive Z axis to the horizontal direction.
inline void applyWarpDirection(sead::Matrix34f& rotation, sead::Vector3f& direction) {
    direction.y = 0.0f;
    direction.normalize();
    sead::Quatf q;
    if (q.makeVectorRotation({0.0f, 0.0f, 1.0f}, direction)) {
        sead::Matrix34f alignment;
        alignment.fromQuat(q);
        rotation.setMul(alignment, rotation);
    }
}

/// The direction rotates both the actor and the offset, but the actor's yaw only rotates the actor.
inline void makeWarpTransform(sead::Matrix34f& result, const sead::Vector3f& scale,
                              const sead::Vector3f& rotation, const sead::Vector3f& offset,
                              const sead::Matrix34f& direction, const sead::Vector3f& target) {
    result.makeS(scale);
    sead::Matrix34f transform;
    transform.makeR(rotation);
    result.setMul(transform, result);
    transform.makeT(offset);
    result.setMul(transform, result);
    result.setMul(direction, result);
    transform.makeT(target);
    result.setMul(transform, result);
}

}  // namespace uking::action
