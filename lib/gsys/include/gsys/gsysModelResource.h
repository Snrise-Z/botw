#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <nn/g3d/ResShaderArchive.h>
#include <nn/g3d/g3d_ResFile.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include <common/aglGPUMemAddr.h>
#include <gsys/gsysG3dResAnimationEx.h>
#include <gsys/gsysG3dResModelEx.h>
#include <gsys/gsysMemBuffer.h>
#include "KingSystem/Utils/Types.h"

namespace nn::gfx {
class ResTexture;
}

namespace gsys {

class IModelResourceCallback;
class ModelShaderArchive;

/// A container for the models loaded from a .bfres file.
class ModelResource {
public:
    /// One node of a name lookup tree.
    class NameNode : public sead::hostio::Node {
    public:
        virtual ~NameNode();

        sead::SafeString mName;  // 0x08
    };

    /// The data needed to create a ModelResource.
    struct CreateArg {
        CreateArg(void* res);

        void pushBack(ModelShaderArchive* shader);

        /// The archive the resource is loaded from.
        void* mRes;  // 0x00
        /// Shader archives that are added to the resource.
        sead::PtrArray<ModelShaderArchive> mShaderArchives;  // 0x08
        /// Inline storage for mShaderArchives.
        ModelShaderArchive* mShaderArchiveBuffer[0x100];  // 0x18
        bool mBindTexture;                                // 0x818
        u8 _819;                                          // 0x819
        bool mCreateShapeInfo;                            // 0x81a
        bool mCreateMaterialInfo;                         // 0x81b
        bool mCreateTextureInfo;                          // 0x81c
        s32 mTextureType;                                 // 0x820
        IModelResourceCallback* mCallback;                // 0x828
    };

    nn::g3d::ResFile* getResFile() const { return mResFile; }

    static ModelResource* create_(const CreateArg& arg, sead::Heap* heap);

    /// Shading model dictionary of the wrapped file.
    nn::g3d::ResShaderArchive* getShaderArchive() const {
        return reinterpret_cast<nn::g3d::ResShaderArchive*>(mResFile);
    }

    u32 getFlags() const { return mFlags; }
    IModelResourceCallback* getCallback() const { return mCallback; }
    u8 getBufferNum() const { return mBufferNum; }

    G3dResModelEx* getG3dResModelEx(int index) const;

    int getModelCount() const { return mResFile->mModelCount; }

    /// Flags that control how the resource is initialized.
    enum Flag {
        Flag_BindTexture = 1 << 0,
        Flag_CreateTextureInfo = 1 << 1,
        Flag_CreateShapeInfo = 1 << 3,
        Flag_CreateMaterialInfo = 1 << 4,
        Flag_Initialized = 1 << 5,
    };

private:
    /// One animation of the temporary table built while initializing the resource.
    struct AnimEntry {
        void* mAnimation;   // 0x00
        const char* mName;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(AnimEntry, 0x10);

    void initialize_(sead::Heap* heap, sead::Heap* heap2);

    u8 _0[0x38];
    nn::g3d::ResFile* mResFile;                 // 0x38
    G3dResModelEx* mModels;                     // 0x40
    nn::gfx::ResTexture** mTextures;            // 0x48
    G3dResAnimationEx* mSkeletalAnimations;     // 0x50
    G3dResAnimationEx* mMaterialAnimations[6];  // 0x58
    u16 mMaterialAnimationCounts[6];            // 0x88
    u8 _94[4];                                  // 0x94
    u32 mShaderArchiveCount;                    // 0x98
    u8 _9c[4];                                  // 0x9c
    ModelShaderArchive* mShaderArchiveArray;    // 0xa0
    u8 _a8[0x20];                               // 0xa8
    MemBuffer mMaterialBuffer;                  // 0xc8
    MemBuffer mBuffer;                          // 0xe8
    agl::GPUMemBlock<u8> mMaterialObjBlock;     // 0x108
    agl::GPUMemBlock<u8> mDisplayListBlock;     // 0x140
    u32 mUsedSize;                              // 0x178
    u32 mFlags;                                 // 0x17c
    IModelResourceCallback* mCallback;          // 0x180
    u8 _188[8];                                 // 0x188
    sead::CriticalSection mCS;                  // 0x190
    u8 _1d0[4];                                 // 0x1d0
    u8 mBufferNum;                              // 0x1d4
    u8 _1d5[3];                                 // 0x1d5
    nn::gfx::MemoryPool mMaterialObjPool;       // 0x1d8
};
KSYS_CHECK_SIZE_NX150(ModelResource, 0x2f8);

/// Manages the model resources that are currently loaded.
class ModelResourceMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelResourceMgr)

public:
    ModelResourceMgr() { mResources.initOffset(0x28); }
    virtual ~ModelResourceMgr();

private:
    /// A user-defined sampler binding built from a resource name.
    struct SamplerFilter {
        u8 mEnabled;                      // 0x00
        u8 _01[0x08 - 0x01];              // 0x01
        sead::FixedSafeString<32> mName;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(SamplerFilter, 0x40);

    u16 mMaxModelNum = 0x400;                             // 0x28
    u16 mMaxShaderNum = 7;                                // 0x2a
    u16 _2c = 0;                                          // 0x2c
    u32 _30 = 1;                                          // 0x30
    u32 _34 = 0;                                          // 0x34
    sead::OffsetList<ModelResource> mResources;           // 0x38
    sead::CriticalSection mCS;                            // 0x50
    u32 _90 = 1;                                          // 0x90
    sead::Vector2f _94{0.0f, 14.0f};                      // 0x94
    u32 _9c = 0;                                          // 0x9c
    sead::UnsafeArray<SamplerFilter, 8> mSamplerFilters;  // 0xa0
};

}  // namespace gsys
