#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadPtrArray.h>
#include <gsys/gsysModel.h>
#include <gsys/gsysModelDrawObj.h>
#include <gsys/gsysModelUnit.h>
#include <heap/seadDisposer.h>
#include <heap/seadHeap.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Resource/resResDerived.h"
#include "KingSystem/Utils/Thread/Task.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::eft {
class EffectModelData;
}

namespace gsys {
class Model;
class ModelDrawObj;
class ModelResource;
class ModelScene;
class ModelUnit;
}  // namespace gsys

namespace ksys::gfx {

/// Renders the trees ("TeraTree") that decorate the terrain.
class ForestRenderer : public sead::hostio::Node {
public:
    ForestRenderer();
    virtual ~ForestRenderer();

    void init(sead::Heap* heap, gsys::ModelScene* scene);

    /// Releases the resources that were loaded by init().
    void releaseResource(bool immediate);

    /// Requests the models that were prepared for the current area to be drawn.
    void requestDraw();

    /// Returns whether the renderer has stopped, i.e. it has no work left to do.
    bool stopped(bool is_stopping);

    /// Allocates and clears the per-instance tree counters that the counting pass accumulates in.
    void resetTreeCounters();
    /// Counts one tree from the placement data in the tree counters (first pass); returns whether
    /// any instance accepted the tree.
    bool countTree(const sead::SafeString& name, const sead::Vector3f& pos_a,
                   const sead::Vector3f& pos_b, f32 distance);
    /// Turns the counts into the vertex offsets of the tree cells and the total vertex count.
    void finalizeTreeCounts();
    /// Allocates the vertex buffers and the per-cell cursors for the counted trees.
    void allocateTreeVertices();
    /// Writes the vertex of one tree to the vertex buffers (second pass).
    bool placeTree(const sead::SafeString& name, const sead::Vector3f& pos_a,
                   const sead::Vector3f& pos_b, f32 distance, f32 arg);
    /// Frees the per-cell cursors, publishes the forest density statistics and marks the renderer
    /// as ready.
    void finishTreeSetup();

    /// Returns the packed (instance, vertex) index of the tree at @a pos, or -1 if none.
    s32 findTreeIndex(const sead::Vector3f& pos);
    /// Updates the tree at packed @a index; if @a reset is true only its flags are cleared.
    void updateTreeInstance(s32 index, bool enabled, bool reset);

    s32 getState() const { return mState; }

private:
    class ModelResHandle;

    /// A model together with the texture binding that is applied to it.
    class ModelBinding {
    public:
        ModelBinding() = default;
        virtual ~ModelBinding();

        /// Binds the given model resources to the model and marks it as bound.
        void bind(const sead::Buffer<ModelResHandle>& res_handles, u32 mask);

        /// Destroys the model and releases its texture binding.
        void release() {
            mTextures.finalize();
            if (mModel) {
                gsys::Model::destroy(mModel);
                mModel = nullptr;
            }
        }

    private:
        friend class ForestRenderer;

        gsys::Model* mModel = nullptr;       // 0x08
        res::ModelTextureBinding mTextures;  // 0x10
        u32 mBound = 0;                      // 0x48
    };

    /// The pair of models (tree and billboard) used by the renderer.
    class ModelPair {
    public:
        ModelPair() = default;
        virtual ~ModelPair();

        /// Creates the models and binds them to the given scene.
        void initialize(sead::Heap* heap, gsys::ModelScene* scene);

        /// Destroys the models and releases their texture bindings.
        void release() {
            for (ModelBinding& model : mModels)
                model.release();
        }

    private:
        friend class ForestRenderer;

        ModelBinding mModels[2];  // 0x08
        s32 mCount = 0;           // 0xa8
    };

    /// Pool of gsys::ModelDrawObj instances that the renderer draws with.
    class ModelDrawObjMgr {
    public:
        ModelDrawObjMgr() = default;
        virtual ~ModelDrawObjMgr();

        /// Creates the draw objects and the index list.
        void initialize(sead::Heap* heap, gsys::ModelScene* scene);

        /// Frees the draw objects and the index list. Safe to call more than once.
        void release() {
            mCS.lock();
            if (mHasDrawObjs & 1) {
                mDrawObjList.freeBuffer();
                if (mDrawObjs) {
                    gsys::ModelDrawObj::freeBuffer(mDrawObjs, 0x900);
                    if (mDrawObjs)
                        operator delete(mDrawObjs);
                    mDrawObjs = nullptr;
                }
                mHasDrawObjs &= ~1u;
            }
            mCS.unlock();
        }

    private:
        sead::CriticalSection mCS;                // 0x08
        u32 mHasDrawObjs = 0;                     // 0x48
        gsys::ModelDrawObj* mDrawObjs = nullptr;  // 0x50
        sead::PtrArrayImpl mDrawObjList;          // 0x58
    };

    class Item;
    class Unit;

    /// One per-instance vertex that the renderer transforms and submits.
    struct Vertex {
        u16 _00;       // 0x00
        u16 mIndex;    // 0x02
        u8 mFlags;     // 0x04
        u8 _05[0x0b];  // 0x05
        u32 _10;       // 0x10
        u32 _14;       // 0x14
        s32 _18;       // 0x18
    };
    KSYS_CHECK_SIZE_NX150(Vertex, 0x1c);

    /// One tree instance that can be drawn by the renderer.
    class Instance {
    public:
        Instance() = default;
        virtual ~Instance();

        /// Allocates the vertex and draw unit buffers and binds them to the given scene.
        void initialize(s32 num_units, bool flag, sead::Heap* heap, sead::Heap* work_heap,
                        gsys::ModelScene* scene);

        /// Updates the draw objects of the instance's units.
        void updateDrawObjects(ModelDrawObjMgr& draw_obj_mgr);

        /// Appends the draw commands of the instance's units to the given item.
        void addDrawUnits(Item& item);

        /// Frees the buffers and draw units owned by the instance.
        void release();

    private:
        friend class ForestRenderer;

        u32 mFlags = 0;                  // 0x08
        sead::Heap* mHeap = nullptr;     // 0x10
        sead::Buffer<Vertex> mVertices;  // 0x18
        s32 mNumDrawUnits = 0;           // 0x28
        u8 _2c[0x04];                    // 0x2c
        void* mDrawUnitData = nullptr;   // 0x30
        /// Per-instance attribute slots; filled with invalid values while inactive.
        struct __attribute__((packed)) Attrib {
            u8 _00 = 0;           // 0x00
            u16 mValue = 0xffff;  // 0x01
            u8 mFlags = 0xff;     // 0x03
        };
        KSYS_CHECK_SIZE_NX150(Attrib, 0x04);

        Attrib mAttribs[9];          // 0x38
        u8 _5c[0x04];                // 0x5c
        s32 mNumUnits = 0;           // 0x60
        u8 _64[0x04];                // 0x64
        Unit* mUnits = nullptr;      // 0x68
        u64 _70 = 0;                 // 0x70
        s32 mNumPositions = 0;       // 0x78
        u8 _7c[0x04];                // 0x7c
        void* mPositions = nullptr;  // 0x80
    };
    KSYS_CHECK_SIZE_NX150(Instance, 0x88);

    /// A draw unit used by an Instance.
    class Unit {
    public:
        Unit() = default;
        virtual ~Unit();

        /// Frees the draw unit and the array it was allocated from.
        void release();

        /// Releases the draw units of the given instance that were allocated from this unit.
        void release(sead::Buffer<Vertex>& vertices, ModelDrawObjMgr& draw_obj_mgr, bool immediate);

    private:
        friend class ForestRenderer;

        s32 mState = 0;                 // 0x08
        u16 mStateFlags = 0;            // 0x0c
        u16 mFlags = 0;                 // 0x0e
        u32 mNumVertices = 0;           // 0x10
        u32 _14 = 0;                    // 0x14
        u64 mVertexBuffer = 0;          // 0x18
        sead::PtrArrayImpl mDrawUnits;  // 0x20
        u64 mModelResource = 0;         // 0x30
        u16 mVertexIndex = 0;           // 0x38
        u8 _3a[0x01];                   // 0x3a
        u8 mRenderViewOption = 0xff;    // 0x3b
        u8 mRenderOption = 0xff;        // 0x3c
        u8 mCalcViewOption = 0xff;      // 0x3d
        u8 _3e[0x02];                   // 0x3e
        u64 mVertexRange = 0;           // 0x40
        u8 _48[0x50];                   // 0x48
    };
    KSYS_CHECK_SIZE_NX150(Unit, 0x98);

    /// One placed tree (position, model unit and the flags that select it).
    class Item {
    public:
        Item() = default;
        virtual ~Item();

        /// Creates the model unit of the item from the given tree resource.
        void createModelUnit(s32 index, const sead::Buffer<ModelResHandle>& res_handles);

    private:
        friend class ForestRenderer;

        u32 mState = 0;                      // 0x08
        u8 _0c[0x04];                        // 0x0c
        gsys::ModelScene* mScene = nullptr;  // 0x10
        sead::PtrArray<u8> mArray;           // 0x18
        /// Selects which half of the draw command buffer is being built.
        u32 mBufferIndex = 0;  // 0x28
        /// Number of draw units registered for the half selected by mBufferIndex.
        u32 mNumDrawUnits = 0;  // 0x2c
        /// Number of draw units that were handed to the draw array for the previous frame.
        u32 mSubmittedNumDrawUnits = 0;    // 0x30
        u32 _34 = 0;                       // 0x34
        gsys::ModelUnit* mUnit = nullptr;  // 0x38
        u64 mTree = 0;                     // 0x40
        /// Bit index of this item in the visibility mask used when drawing.
        s32 mViewIndex = -1;  // 0x48
        /// Index of the item's tree data in the placement array.
        s32 mTreeIndex = -1;               // 0x4c
        const char* mModelName = nullptr;  // 0x50
        u8 mVisible = 0;                   // 0x58
    };
    KSYS_CHECK_SIZE_NX150(Item, 0x60);

    /// Container for the placed trees.
    class ItemArray {
    public:
        ItemArray() = default;
        virtual ~ItemArray();

        /// Frees the item array.
        void release() {
            delete[] mItems;
            mItems = nullptr;
            mCount = 0;
        }

    private:
        friend class ForestRenderer;

        s32 mCount = 0;          // 0x08
        u8 _0c[0x04];            // 0x0c
        Item* mItems = nullptr;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(ItemArray, 0x18);

    /// Container for the tree instances.
    class InstanceArray {
    public:
        InstanceArray() = default;

        /// Allocates the instance array and constructs its elements.
        __attribute__((noinline)) void initialize(s32 count, sead::Heap* heap, s32 alignment);

    private:
        friend class ForestRenderer;

        s32 mCount = 0;                  // 0x00
        u8 _04[0x04];                    // 0x04
        Instance* mInstances = nullptr;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(InstanceArray, 0x10);

    /// A model resource handle plus the extra state used by the renderer.
    class ModelResHandle {
    public:
        ModelResHandle() = default;
        virtual ~ModelResHandle();

        /// Loads the model resource and registers its effect model.
        bool loadModel();

    private:
        friend class ForestRenderer;

        u8 mState = 0;                                 // 0x08
        u8 mType = 0xff;                               // 0x09
        u8 _0a[0x06];                                  // 0x0a
        const char* mName = nullptr;                   // 0x10
        res::ResDerived mHandle;                       // 0x18
        eft::EffectModelData* mEffectModel = nullptr;  // 0x68
    };
    KSYS_CHECK_SIZE_NX150(ModelResHandle, 0x70);

    /// Holds the post-run result flag for the associated ksys task.
    struct TaskFlags {
        u32 mCancelled = 0;  // 0x1b8

        void invoked1(ksys::TaskPostRunResult* result, const ksys::TaskPostRunContext& ctx);
    };
    KSYS_CHECK_SIZE_NX150(TaskFlags, 0x04);

    bool invoked2(void* arg);
    bool invoked3(void* arg);

    sead::CriticalSection mCS;        // 0x08
    sead::Heap* mWorkHeap = nullptr;  // 0x48
    u32 mFlags = 0;                   // 0x50
    s32 mState = 0;                   // 0x54
    u32 mPhase = 0;                   // 0x58
    s32 _5c = -1;                     // 0x5c
    s32 mStopCount = 0;               // 0x60
    u8 _64[0x04];                     // 0x64

    ModelDrawObjMgr mDrawObjMgr;  // 0x68

    InstanceArray mInstanceArray;  // 0xd0

    ItemArray mItemArray;  // 0xe0

    sead::Buffer<ModelResHandle> mResHandles;  // 0xf8

    ModelPair mModelPair;  // 0x108

    TaskFlags mTaskFlags;  // 0x1b8
    u8 _1bc[0x04];         // 0x1bc

    ksys::TaskPostRunCallbackT<TaskFlags> mPostRunCallback;  // 0x1c0
    ksys::TaskDelegateT<ForestRenderer> mRunCallback;        // 0x1e0
    ksys::TaskDelegateT<ForestRenderer> mRunCallback2;       // 0x200

    u32 mNumVertices = 0;  // 0x220
    u32 _224;              // 0x224
    u64 _228 = 0;          // 0x228
    u64 _230 = 0;          // 0x230
};
KSYS_CHECK_SIZE_NX150(ForestRenderer, 0x238);

}  // namespace ksys::gfx
