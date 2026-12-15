#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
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
    SEAD_RTTI_BASE(OcclusionQuery)
public:
    OcclusionQuery();

    virtual int getType() const;
    virtual ~OcclusionQuery();

    void initialize(sead::Heap* heap);

    /// The data of one occlusion query slot.
    // TODO: the layout has not been decompiled yet.
    class QueryData;

private:
    u8 _08;  // 0x08
public:
    /// Bit mask of the query slots that hold a valid result.
    u16 mValidMask;  // 0x0a
private:
    u8 _0c[0x78 - 0x0c];  // 0x0c
};

KSYS_CHECK_SIZE_NX150(OcclusionQuery, 0x78);

}  // namespace agl::cull
