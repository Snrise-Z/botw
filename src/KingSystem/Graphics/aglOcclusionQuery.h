#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl {

class DrawContext;
class UniformBlock;

namespace cull {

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

    /// Renders the query into the given uniform block.
    virtual void calcGPU(UniformBlock* block, s32 index) const;
    /// True if the given point is inside the query volume.
    virtual bool isInside_(const sead::Vector3f& pos) const;
    /// Sets up the shader data of the query for the given draw context.
    virtual void loadTypeData(DrawContext* drawContext, const UniformBlock& block) const;
    /// Draws the query from the given uniform block.
    virtual void drawIndexStream(DrawContext* drawContext, s32 index, const UniformBlock& block,
                                 s32) const;

    void initialize(sead::Heap* heap);

    /// The data of one occlusion query slot.
    // TODO: the layout has not been decompiled yet.
    class QueryData;

public:
    /// The counter slot the next GPU counter report of this query is written to.
    u8 mCounterIndex;  // 0x08
    /// Bit mask of the query slots that hold a valid result.
    u16 mValidMask;  // 0x0a
private:
    u8 _0c[0x78 - 0x0c];  // 0x0c
};

KSYS_CHECK_SIZE_NX150(OcclusionQuery, 0x78);

}  // namespace cull
}  // namespace agl
