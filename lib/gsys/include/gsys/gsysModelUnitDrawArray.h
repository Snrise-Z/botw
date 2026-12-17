#pragma once

#include <basis/seadTypes.h>
#include <detail/aglUniformBlock.h>
#include <hostio/seadHostIONode.h>
#include <math/seadBoundBox.h>
#include <math/seadMatrix.h>
#include <prim/seadTypedBitFlag.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelDrawObjStream.h"

namespace sead {
class Heap;
}

namespace gsys {

class ModelDrawObj;
class ModelRenderCache;
class ModelRenderUnitNW;
class ModelScene;
class ModelUnit;

// TODO
class ModelUnitDrawArray : public sead::hostio::Node {
public:
    struct CreateArg {
        CreateArg();

        s32 mNumDrawUnits;          // 0x0
        bool mCreateDrawObjs;       // 0x4
        bool mCreateLocalLightMap;  // 0x5
    };

    ModelUnitDrawArray();
    virtual ~ModelUnitDrawArray();

    /// Sets the number of draw units that are bound to the array.
    void setSize(int size);
    int getSize() const;

    /// Registers the draw objects of the array with the scene.
    void bind(const ModelScene* scene);
    /// Sorts the draw objects of the given view by depth.
    void sort(int view_index);
    /// Writes the instance data of the given draw object into its uniform block.
    void flushUBO(int index);
    /// Refreshes the local matrix of the units; @a local_matrix_update marks the draw objects as
    /// dirty.
    void updateLocalMatrix(bool local_matrix_update);
    /// Whether the draw objects of the array are queued z-sorted by depth.
    bool isZSortEnabled() const;

private:
    friend class EffectModelDrawUnit;
    friend class ModelUnit;
    friend class ModelNW;

    bool initialize_(ModelUnit* unit, const CreateArg& arg, sead::Heap* heap,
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

    /// Draws one shape of the cache. \a shape_index has to be below the number of meshes of the
    /// shape for the shape to be drawn. The template parameters select the occlusion query test
    /// and whether the shape is drawn through its display list or through its sub meshes.
    template <bool tOcclusionQuery, bool tDisplayList>
    void drawShape_(agl::DrawContext* draw_context, ModelRenderCache* cache, s32 shape_index,
                    const agl::cull::OcclusionQuery* query) const;

    /// The flags of the draw array.
    enum class Flag : u8 {
        /// Set while the draw objects have to be updated because the unit's local matrix changed.
        LocalMatrixUpdate = 1 << 0,
        /// Whether the draw objects of a view are sorted by depth.
        ZSort = 1 << 1,
        /// Whether the unit has a translucent material; its draw objects are then sorted from back
        /// to front.
        Translucent = 1 << 3,
        /// Whether the draw object buffer was allocated by this array and has to be released.
        OwnsDrawObjects = 1 << 4,
    };

    ModelUnit* mUnit;  // 0x08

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
        /// The buffer of draw units that the stream draws, either the sorted draw objects or the
        /// draw units bound to the array.
        const void* mDrawData;            // 0x00
        agl::UniformBlock mUniformBlock;  // 0x08
        ModelDrawObjStream mStream;       // 0x80
    };
    KSYS_CHECK_SIZE_NX150(DrawStream, 0xa0);

    /// The number of draw units that are bound to the array.
    s32 mSize;  // 0x1c
    /// The draw objects of this array, or nullptr if the array only refers to other models' draw
    /// objects.
    ModelDrawObj* mDrawObjects;  // 0x20
    u32 mNumDrawStreams;         // 0x28
    u32 _2c;                     // 0x2c
    DrawStream* mDrawStreams;    // 0x30
    /// The local matrix of the unit's root bone, scaled by its local scale.
    sead::Matrix34f mMatrix;              // 0x38
    sead::TypedBitFlag<Flag, u8> mFlags;  // 0x68
    /// The bound box of the draw objects. The box of an array that has not been drawn yet is
    /// undefined, i.e. no point is inside it.
    sead::BoundBox3f mBoundBox;  // 0x6c
};
KSYS_CHECK_SIZE_NX150(ModelUnitDrawArray, 0x88);

}  // namespace gsys
