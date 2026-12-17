#pragma once

#include <basis/seadTypes.h>
#include <detail/aglUniformBlock.h>
#include <hostio/seadHostIONode.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelDrawObjStream.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelUnit;
class ModelRenderUnitNW;
class ModelRenderCache;

// TODO
class ModelUnitDrawArray : public sead::hostio::Node {
public:
    struct CreateArg {
        CreateArg();

        u32 mNumDrawUnits;          // 0x0
        bool mCreateDrawObjs;       // 0x4
        bool mCreateLocalLightMap;  // 0x5
    };

    ModelUnitDrawArray();
    virtual ~ModelUnitDrawArray();

    void setSize(int size);
    int getSize() const { return mSize; }

private:
    friend class EffectModelDrawUnit;
    friend class ModelUnit;
    friend class ModelNW;

    void initialize_(ModelUnit* unit, const CreateArg& arg, sead::Heap* heap,
                     sead::Heap* debug_heap);

    /// Rebuilds the draw units after the model was edited.
    void reset_();

    ModelRenderUnitNW* createModelRenderUnitNW_(int shape_index, sead::Heap* heap);
    bool createLocalLightMapObj(sead::Heap* heap);

    /// The variants of drawEachNode_. The template parameters select whether an occlusion query,
    /// a shape display list and the object stream are used.
    template <bool tOcclusionQuery, bool tDisplayList, bool tObjectStream>
    int drawEachNode_(ModelRenderCache* cache, const ModelRenderUnitNW* unit, int mesh_index,
                      u32 lod) const;

    /// Draws one shape of the cache. The template parameters select the occlusion query test and
    /// whether the shape is drawn through its display list or through its sub meshes.
    template <bool tOcclusionQuery, bool tDisplayList>
    void drawShape_(agl::DrawContext* draw_context, ModelRenderCache* cache, s32 shape_index,
                    const agl::cull::OcclusionQuery* query) const;

    u8 _08[0x8];  // 0x08

public:
    using DrawEachNodeFunc = int (ModelUnitDrawArray::*)(ModelRenderCache*,
                                                         const ModelRenderUnitNW*, int, u32) const;

    /// The drawEachNode_ variants, indexed by a render cache's occlusion query, display list and
    /// pass flags.
    static constexpr DrawEachNodeFunc cDrawEachNodeFuncs[8] = {
        &ModelUnitDrawArray::drawEachNode_<false, false, false>,
        &ModelUnitDrawArray::drawEachNode_<false, false, true>,
        &ModelUnitDrawArray::drawEachNode_<false, true, false>,
        &ModelUnitDrawArray::drawEachNode_<false, true, true>,
        &ModelUnitDrawArray::drawEachNode_<true, false, false>,
        &ModelUnitDrawArray::drawEachNode_<true, false, true>,
        &ModelUnitDrawArray::drawEachNode_<true, true, false>,
        &ModelUnitDrawArray::drawEachNode_<true, true, true>,
    };

    /// The buffer of per-instance draw units that is currently bound.
    void* mDrawData;  // 0x10
    /// The number of draw units in the buffer.
    s32 mNumDrawUnits;  // 0x18

private:
    /// One view's draw stream: the uniform block the instances of that view are written to and
    /// the draw objects that are queued for it.
    struct DrawStream {
        u8 _00[0x08];                     // 0x00
        agl::UniformBlock mUniformBlock;  // 0x08
        ModelDrawObjStream mStream;       // 0x80
    };
    KSYS_CHECK_SIZE_NX150(DrawStream, 0xa0);

    s32 mSize;                 // 0x1c
    u8 _20[0x08];              // 0x20
    u32 mNumDrawStreams;       // 0x28
    u32 _2c;                   // 0x2c
    DrawStream* mDrawStreams;  // 0x30
    u8 _38[0x88 - 0x38];       // 0x38
};
KSYS_CHECK_SIZE_NX150(ModelUnitDrawArray, 0x88);

}  // namespace gsys
