#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <container/seadPtrArray.h>
#include <container/seadSafeArray.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include <nn/g3d/g3d_ResFile.h>
#include <nn/g3d/g3d_ResShaderArchive.h>
#include <nn/gfx/gfx_MemoryPool.h>
#include <prim/seadBitFlag.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadCriticalSection.h>

#include <common/aglGPUMemAddr.h>
#include <gsys/gsysG3dResAnimationEx.h>
#include <gsys/gsysG3dResModelEx.h>
#include <gsys/gsysIModelResourceCallback.h>
#include <gsys/gsysMemBuffer.h>
#include <gsys/gsysModelResourceSetupArg.h>
#include "KingSystem/Utils/Types.h"

namespace nn::g3d {
class ResMaterial;
class ResModel;
class ResShaderProgram;
}  // namespace nn::g3d

namespace nn::gfx {
class ResTexture;
}

namespace gsys {

class G3dResMaterialEx;
class ModelShaderArchive;

/// A container for the models loaded from a .bfres file.
class ModelResource : public sead::IDisposer, public sead::hostio::Node {
public:
    /// One node of a name lookup tree.
    class NameNode : public sead::hostio::Node {
    public:
        virtual ~NameNode();
    };
    KSYS_CHECK_SIZE_NX150(NameNode, 0x08);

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

    /// The result of create_.
    struct CreateResult {
        ModelResource* mResource;  // 0x00
        bool mCreated;             // 0x08
    };

    ModelResource(const CreateArg& arg, sead::Heap* heap, sead::Heap* heap2);
    virtual ~ModelResource();

    nn::g3d::ResFile* getResFile() const { return mResFile; }

    static CreateResult create_(const CreateArg& arg, sead::Heap* heap);

    /// Destroys a resource that was created with create_.
    static void destroy(ModelResource* resource);

    /// Whether the resource has finished initializing.
    bool isValid() const;

    /// Shading model dictionary of the wrapped file.
    nn::g3d::ResShaderArchive* getShaderArchive() const {
        return reinterpret_cast<nn::g3d::ResShaderArchive*>(mResFile);
    }

    u32 getFlags() const { return mFlags; }
    IModelResourceCallback* getCallback() const { return mCallback; }
    u8 getBufferNum() const { return mBufferNum; }

    G3dResModelEx* getG3dResModelEx(int index);
    G3dResAnimationEx* getG3dResSkeletalAnmEx(int index);
    G3dResAnimationEx* getG3dResMaterialAnmEx(MaterialAnmType type, int index);

    /// Looks up the shader program for `model` and `material` in the wrapped shader archives.
    nn::g3d::ResShaderProgram* searchModelShader(const nn::g3d::ResModel* model,
                                                 const G3dResMaterialEx* material) const;
    /// Index of the skeletal animation with the given name, or -1.
    s32 searchG3dResSkeletalAnmExIndex(const sead::SafeStringBase<char>& name) const;
    /// Index of the material animation of the given type with the given name, or -1.
    s32 searchG3dResMaterialAnmExIndex(MaterialAnmType type,
                                       const sead::SafeStringBase<char>& name) const;

    /// The number of material animations of the given type held by the resource.
    u16 getMaterialAnmNum(MaterialAnmType type) const {
        return mMaterialAnimationCounts[static_cast<u32>(type)];
    }

    size_t getResFileSize() const;

    int getModelCount() const { return mResFile->mModelCount; }

    void countUpAnimationReferenceCounter();
    void countDownAnimationReferenceCounter();
    u32 getAnimationReferenceCounter() const;

    /// Flags that control how the resource is initialized.
    enum Flag {
        Flag_BindTexture = 1 << 0,
        Flag_CreateTextureInfo = 1 << 1,
        /// Set while the resource needs the manager to look into it.
        Flag_UpdateRequested = 1 << 2,
        Flag_CreateShapeInfo = 1 << 3,
        Flag_CreateMaterialInfo = 1 << 4,
        Flag_Initialized = 1 << 5,
    };

private:
    friend class ModelResourceMgr;

    /// One animation of the temporary table built while initializing the resource.
    struct AnimEntry {
        void* mAnimation;   // 0x00
        const char* mName;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(AnimEntry, 0x10);

    void initialize_(sead::Heap* heap, sead::Heap* heap2);

    sead::ListNode mListNode;                            // 0x28
    nn::g3d::ResFile* mResFile;                          // 0x38
    G3dResModelEx* mModels;                              // 0x40
    nn::gfx::ResTexture** mTextures;                     // 0x48
    G3dResAnimationEx* mSkeletalAnimations;              // 0x50
    G3dResAnimationEx* mMaterialAnimations[6];           // 0x58
    u16 mMaterialAnimationCounts[6];                     // 0x88
    u8 _94[4];                                           // 0x94
    u32 mShaderArchiveCount;                             // 0x98
    u8 _9c[4];                                           // 0x9c
    ModelShaderArchive* mShaderArchiveArray;             // 0xa0
    sead::PtrArray<ModelShaderArchive> mShaderArchives;  // 0xa8
    NameNode mNameNodes[2];                              // 0xb8
    MemBuffer mMaterialBuffer;                           // 0xc8
    MemBuffer mBuffer;                                   // 0xe8
    agl::GPUMemBlock<u8> mMaterialObjBlock;              // 0x108
    agl::GPUMemBlock<u8> mDisplayListBlock;              // 0x140
    u32 mUsedSize;                                       // 0x178
    u32 mFlags;                                          // 0x17c
    IModelResourceCallback* mCallback;                   // 0x180
    sead::Atomic<u32> mAnimationReferenceCounter;        // 0x188
    u8 _18c[4];                                          // 0x18c
    mutable sead::CriticalSection mCS;                   // 0x190
    s32 mIndex;                                          // 0x1d0
    u8 mBufferNum;                                       // 0x1d4
    u8 _1d5[3];                                          // 0x1d5
    nn::gfx::MemoryPool mMaterialObjPool;                // 0x1d8
};
KSYS_CHECK_SIZE_NX150(ModelResource, 0x2f8);

/// Manages the model resources that are currently loaded.
class ModelResourceMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ModelResourceMgr)

public:
    ModelResourceMgr() { mResources.initOffset(0x28); }
    virtual ~ModelResourceMgr();

    /// The resource found by search_.
    struct SearchResult {
        ModelResource* mResource;  // 0x00
    };

    /// Requests that update() processes; raised while adding resources and by the debug editor.
    enum Flag {
        Flag_RequestShaderBindReset = 1 << 1,
        Flag_RequestShaderBindResetWithFlag = 1 << 2,
        Flag_ResourcesChanged = 1 << 3,
        Flag_RequestSamplerUpdate = 1 << 4,
        Flag_SamplersUpdated = 1 << 7,
        Flag_RequestResourceCheck = 1 << 8,
        Flag_ResourceUpdateRequested = 1 << 9,
        Flag_SortResources = 1 << 10,
    };

    /// How update() orders the resource list.
    enum SortMode {
        SortMode_None = 0,
        SortMode_Index = 1,
        SortMode_FileSize = 2,
    };

    /// The sampler settings that mSamplerOverrideFlags overrides, in the order they are applied to
    /// the SamplerInfo.
    enum SamplerOverride {
        SamplerOverride_LodBias = 1 << 0,
        SamplerOverride_MinLod = 1 << 1,
        SamplerOverride_MaxLod = 1 << 2,
        SamplerOverride_FilterMode = 1 << 3,
        SamplerOverride_MipFilter = 1 << 4,
    };

    void initialize(sead::Heap* heap, sead::Heap* heap2);
    void update(sead::Heap* heap);
    /// Updates the shaders of every model except the Mii face model, which has its own shader.
    void resetShaderBind(u32 flag, sead::Heap* heap);
    /// Whether `model` is one of the models of the loaded resources.
    bool isExist(const nn::g3d::ResModel* model) const;
    /// Whether `resource` is currently managed.
    bool isExist(const ModelResource* resource) const;
    /// Looks up the model with the given name in the loaded resources.
    nn::g3d::ResModel* searchResModel(const sead::SafeStringBase<char>& name) const;

private:
    friend class ModelResource;

    bool search_(const void* key, SearchResult* result);
    void add_(ModelResource* resource);
    bool remove_(ModelResource* resource);

    /// A user-defined sampler binding built from a resource name.
    struct SamplerFilter {
        u8 mEnabled;                      // 0x00
        u8 _01[0x08 - 0x01];              // 0x01
        sead::FixedSafeString<32> mName;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(SamplerFilter, 0x40);

    /// Bits 2..3 of mTextureDictOptions hold a two-bit mode; mode 1 resolves the texture
    /// dictionaries of the resources again whenever the resource list changes. The meaning of the
    /// remaining bits is not known yet.
    enum SetupOption {
        SetupOption_TextureDictModeMask = 0xc,
        SetupOption_TextureDictResolve = 0x4,
    };

    sead::BitFlag<u16> mFlags = static_cast<u16>(Flag_SortResources);  // 0x28
    u16 mTextureDictOptions = 7;                                       // 0x2a
    sead::BitFlag<u16> mSamplerOverrideFlags;                          // 0x2c
    u32 mSortMode = SortMode_Index;                                    // 0x30
    u32 mNextResourceIndex = 0;                                        // 0x34
    sead::OffsetList<ModelResource> mResources;                        // 0x38
    mutable sead::CriticalSection mCS;                                 // 0x50
    u32 mMaxAnisotropy = 1;                                            // 0x90
    f32 mMinLod = 0.0f;                                                // 0x94
    f32 mMaxLod = 14.0f;                                               // 0x98
    f32 mLodBias = 0.0f;                                               // 0x9c
    sead::UnsafeArray<SamplerFilter, 8> mSamplerFilters;               // 0xa0
};
KSYS_CHECK_SIZE_NX150(ModelResourceMgr, 0x2a0);

}  // namespace gsys
