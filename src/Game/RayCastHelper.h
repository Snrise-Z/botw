#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RayCastForRequest;
}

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

/// Casts a ray from @a start to @a end after adding @a y_offset to the Y coordinate of both
/// positions. Writes the hit position and hit normal, and optionally some hit information, to the
/// output pointers. Returns whether the ray hit.
bool rayCastSimple(const sead::Vector3f& start, const sead::Vector3f& end, sead::Vector3f* hit_pos,
                   sead::Vector3f* hit_normal, void* hit_info, f32 y_offset);

/// Casts a ray from @a start along @a dir for up to @a dist units and stores the ground hit
/// position in @a hit_pos. Returns whether the ray hit the ground.
bool raycastBgAlongDirMaybe(f32 dist, sead::Vector3f* hit_pos, const sead::Vector3f& start,
                            const sead::Vector3f& dir);

/// Casts a ray from @a start to @a end against the ground layers, after adding @a y_offset to the
/// Y coordinate of both positions. Writes the hit position and hit normal, and optionally some hit
/// information, to the output pointers. Returns whether the ray hit.
bool raycastEntityGroundWithYOffset(const sead::Vector3f& start, const sead::Vector3f& end,
                                    s32 type, sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                    void* hit_info, f32 y_offset);

/// Queues an asynchronous ground ray cast on @a cast from @a start to @a end. The result can be
/// read once ksys::phys::RayCastForRequest::isCasted() returns true. Returns whether the request
/// was queued.
/// The body (0x710072ec24) has not been decompiled yet; only its signature is known.
bool requestRaycastEntityGround(ksys::phys::RayCastForRequest* cast, const sead::Vector3f& start,
                                const sead::Vector3f& end, s32 type, f32 y_offset);

/// Casts a ray from @a start to @a end against the ground and water layers, after adding
/// @a y_offset to the Y coordinate of both positions. Writes the hit position and hit normal, and
/// optionally some hit information, to the output pointers. Returns whether the ray hit.
bool raycastEntityGroundAndWaterWithYOffset(const sead::Vector3f& start, const sead::Vector3f& end,
                                            sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                            void* hit_info, f32 y_offset);

/// Casts a ray from @a start to @a end against the ground layers of @a actor's physics group,
/// after adding @a y_offset to the Y coordinate of both positions. Writes the hit position and hit
/// normal, and optionally some hit information, to the output pointers. Returns whether the ray
/// hit. The body (0x710072eb10) has not been decompiled yet; only its signature is known.
bool raycastEntityGroundWithYOffsetActorGroup(const sead::Vector3f& start,
                                              const sead::Vector3f& end, s32 type,
                                              ksys::act::Actor* actor, sead::Vector3f* hit_pos,
                                              sead::Vector3f* hit_normal, void* hit_info,
                                              f32 y_offset);

/// Casts against ground and objects after applying the same Y offset to both endpoints.
bool raycastEntityGroundAndObjectWithYOffset(const sead::Vector3f& start, const sead::Vector3f& end,
                                             s32 type, sead::Vector3f* hit_pos,
                                             sead::Vector3f* hit_normal, void* hit_info,
                                             f32 y_offset);

/// Casts a ray from @a start to @a end against the ground, object and rope layers, after adding
/// @a y_offset to the Y coordinate of both positions. Writes the hit position and hit normal, and
/// optionally some hit information, to the output pointers. Returns whether the ray hit.
bool raycastEntityGroundObjectRopeWithYOffset(const sead::Vector3f& start,
                                              const sead::Vector3f& end, s32 type,
                                              sead::Vector3f* hit_pos, sead::Vector3f* hit_normal,
                                              void* hit_info, f32 y_offset);

}  // namespace uking::act
