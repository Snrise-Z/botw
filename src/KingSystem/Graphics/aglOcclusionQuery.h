#pragma once

#include <math/seadVector.h>
#include <nvn/nvn.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUMemBlock.h"

namespace sead {
class Heap;
}

namespace agl {

class DrawContext;
class UniformBlock;

namespace cull {

/// An occlusion query: a small GPU buffer the visibility query of one shape is rendered into.
class OcclusionQuery {
    SEAD_RTTI_BASE(OcclusionQuery)

public:
    OcclusionQuery();
    virtual s32 getType() const = 0;
    virtual ~OcclusionQuery();

    /// Renders the query into the given uniform block.
    virtual void calcGPU(UniformBlock* block, s32 index) const;
    /// True if the given point is inside the query volume.
    virtual bool isInside_(const sead::Vector3f& pos) const;
    /// Sets up the shader data of the query for the given draw context.
    virtual void loadTypeData(DrawContext* draw_context, const UniformBlock& block) const;
    /// Draws the query from the given uniform block.
    virtual void drawIndexStream(DrawContext* draw_context, s32 index, const UniformBlock& block,
                                 s32) const;

    void initialize(sead::Heap* heap);

    /// Reads back the GPU counter at the given query slot and returns whether it is non-zero.
    bool getZPassCount(u64* out, s32 index) const;

    /// The query buffer that the conditional render enable test reads its address from.
    const NVNbuffer& getBufferObj() const { return mBuffer; }

    /// The data of one occlusion query slot.
    class QueryData;

public:
    /// The counter slot the next GPU counter report of this query is written to.
    u8 mCounterIndex;  // 0x08
    /// Bit mask of the query slots that hold a valid result.
    u16 mValidMask;  // 0x0a

protected:
    alignas(8) NVNbuffer mBuffer;        // 0x10
    GPUMemBlock<QueryData> mQueryBlock;  // 0x40
};

KSYS_CHECK_SIZE_NX150(OcclusionQuery, 0x78);

}  // namespace cull
}  // namespace agl
