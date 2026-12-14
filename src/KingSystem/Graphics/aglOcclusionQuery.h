#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::cull {

/// An occlusion query.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the size and interface the decompiled callers need.
class OcclusionQuery {
public:
    OcclusionQuery();
    virtual ~OcclusionQuery();

    void initialize(sead::Heap* heap);

private:
    u8 _08;  // 0x08
public:
    /// Bit mask of the query slots that hold a valid result.
    u16 mValidMask;  // 0x0a
private:
    u8 _0c[0x78 - 0x0c];  // 0x0c
};

KSYS_CHECK_SIZE_NX150(OcclusionQuery, 0x78);

/// An occlusion query that culls a sphere.
class OcclusionQuerySphere3f : public OcclusionQuery {
public:
    ~OcclusionQuerySphere3f() override;

    sead::Vector3f mCenter;  // 0x78
    f32 mRadius;             // 0x84
};

KSYS_CHECK_SIZE_NX150(OcclusionQuerySphere3f, 0x88);

/// An occlusion query that culls an axis-aligned bound box.
class OcclusionQueryBoundBox3f : public OcclusionQuery {
public:
    ~OcclusionQueryBoundBox3f() override;

    sead::BoundBox3f mBounds;  // 0x78
};

KSYS_CHECK_SIZE_NX150(OcclusionQueryBoundBox3f, 0x90);

}  // namespace agl::cull
