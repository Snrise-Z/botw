#pragma once

#include <basis/seadTypes.h>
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

    void x_2();
    void x_3(const sead::SafeString& name, const sead::Vector3f& pos_a, const sead::Vector3f& pos_b,
             f32 distance);
    void x_4();
    void x_5();
    void x_6(const sead::SafeString& name, const sead::Vector3f& pos_a, const sead::Vector3f& pos_b,
             f32 distance, f32 arg);
    void x();

    s32 x_7(const sead::Vector3f& vec);
    void x_8(s32 index, bool x, bool y);

    s32 getState() const { return mState; }

private:
    /// A model together with the texture binding that is applied to it.
    class ModelBinding {
    public:
        ModelBinding() = default;
        virtual ~ModelBinding();

        /// Destroys the model and releases its texture binding.
        void release() {
            mTextures.finalize();
            if (mModel) {
                gsys::Model::destroy(mModel);
                mModel = nullptr;
            }
        }

    private:
        gsys::Model* mModel = nullptr;       // 0x08
        res::ModelTextureBinding mTextures;  // 0x10
        u32 mBound = 0;                      // 0x48
    };

    /// The pair of models (tree and billboard) used by the renderer.
    class ModelPair {
    public:
        ModelPair() = default;
        virtual ~ModelPair();

        /// Destroys the models and releases their texture bindings.
        void release() {
            for (ModelBinding& model : mModels)
                model.release();
        }

    private:
        ModelBinding mModels[2];  // 0x08
        s32 mCount = 0;           // 0xa8
    };

    /// Pool of gsys::ModelDrawObj instances that the renderer draws with.
    class ModelDrawObjMgr {
    public:
        ModelDrawObjMgr() = default;
        virtual ~ModelDrawObjMgr();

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

    class Unit;

    /// One tree instance that can be drawn by the renderer.
    class Instance {
    public:
        Instance() = default;
        virtual ~Instance();

        /// Frees the buffers and draw units owned by the instance.
        void release();

    private:
        u32 mFlags = 0;                 // 0x08
        sead::Heap* mHeap = nullptr;    // 0x10
        s32 mNumVertices = 0;           // 0x18
        u8 _1c[0x04];                   // 0x1c
        void* mVertexData = nullptr;    // 0x20
        s32 mNumDrawUnits = 0;          // 0x28
        u8 _2c[0x04];                   // 0x2c
        void* mDrawUnitData = nullptr;  // 0x30
        u8 _38[0x28];                   // 0x38
        s32 mNumUnits = 0;              // 0x60
        u8 _64[0x04];                   // 0x64
        Unit* mUnits = nullptr;         // 0x68
        u8 _70[0x04];                   // 0x70
        u32 _74 = 0;                    // 0x74
        s32 mNumPositions = 0;          // 0x78
        u8 _7c[0x04];                   // 0x7c
        void* mPositions = nullptr;     // 0x80
    };
    KSYS_CHECK_SIZE_NX150(Instance, 0x88);

    /// A draw unit used by an Instance.
    class Unit {
    public:
        Unit() = default;
        virtual ~Unit();

        /// Frees the draw unit and the array it was allocated from.
        void release();

    private:
        s32 mState = 0;                 // 0x08
        u16 _0c = 0;                    // 0x0c
        u16 _0e = 0;                    // 0x0e
        u32 _10 = 0;                    // 0x10
        u32 _14 = 0;                    // 0x14
        u64 _18 = 0;                    // 0x18
        sead::PtrArrayImpl mDrawUnits;  // 0x20
        u64 _30 = 0;                    // 0x30
        u16 _38 = 0;                    // 0x38
        u8 _3a[0x01];                   // 0x3a
        u8 _3b = 0xff;                  // 0x3b
        u8 _3c = 0xff;                  // 0x3c
        u8 _3d = 0xff;                  // 0x3d
        u8 _3e[0x02];                   // 0x3e
        u64 _40 = 0;                    // 0x40
        u8 _48[0x50];                   // 0x48
    };
    KSYS_CHECK_SIZE_NX150(Unit, 0x98);

    /// One placed tree (position, model unit and the flags that select it).
    class Item {
    public:
        Item() = default;
        virtual ~Item();

    private:
        u32 mState = 0;                      // 0x08
        u8 _0c[0x04];                        // 0x0c
        gsys::ModelScene* mScene = nullptr;  // 0x10
        sead::PtrArrayImpl mArray;           // 0x18
        u32 _28 = 0;                         // 0x28
        u32 _2c = 0;                         // 0x2c
        u32 _30 = 0;                         // 0x30
        u32 _34 = 0;                         // 0x34
        gsys::ModelUnit* mUnit = nullptr;    // 0x38
        u64 _40 = 0;                         // 0x40
        s32 _48 = -1;                        // 0x48
        s32 _4c = -1;                        // 0x4c
        u64 _50 = 0;                         // 0x50
        u8 mVisible = 0;                     // 0x58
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
        s32 mCount = 0;          // 0x08
        u8 _0c[0x04];            // 0x0c
        Item* mItems = nullptr;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(ItemArray, 0x18);

    /// A model resource handle plus the extra state used by the renderer.
    class ModelResHandle {
    public:
        ModelResHandle() = default;
        virtual ~ModelResHandle();

    private:
        u8 mFlags = 0;                             // 0x08
        u8 mState = 0xff;                          // 0x09
        u8 _0a[0x06];                              // 0x0a
        gsys::ModelResource* mResource = nullptr;  // 0x10
        res::ResDerived mHandle;                   // 0x18
        u64 _68 = 0;                               // 0x68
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
    u32 _60 = 0;                      // 0x60
    u8 _64[0x04];                     // 0x64

    ModelDrawObjMgr mDrawObjMgr;  // 0x68

    s32 mInstanceCount = 0;          // 0xd0
    u8 _d4[0x04];                    // 0xd4
    Instance* mInstances = nullptr;  // 0xd8

    ItemArray mItemArray;                   // 0xe0
    s32 mResHandleCount = 0;                // 0xf8
    u8 _fc[0x04];                           // 0xfc
    ModelResHandle* mResHandles = nullptr;  // 0x100

    ModelPair mModelPair;  // 0x108

    TaskFlags mTaskFlags;  // 0x1b8
    u8 _1bc[0x04];         // 0x1bc

    ksys::TaskPostRunCallbackT<TaskFlags> mPostRunCallback;  // 0x1c0
    ksys::TaskDelegateT<ForestRenderer> mRunCallback;        // 0x1e0
    ksys::TaskDelegateT<ForestRenderer> mRunCallback2;       // 0x200

    u32 _220 = 0;  // 0x220
    u32 _224;      // 0x224
    u64 _228 = 0;  // 0x228
    u64 _230 = 0;  // 0x230
};
KSYS_CHECK_SIZE_NX150(ForestRenderer, 0x238);

}  // namespace ksys::gfx
