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
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include <gsys/gsysG3dResModelEx.h>
#include "KingSystem/Utils/Types.h"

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

private:
    u8 _0[0x38];
    nn::g3d::ResFile* mResFile;         // 0x38
    G3dResModelEx* mModels;             // 0x40
    u8 _48[0x17c - 0x48];               // 0x48
    u32 mFlags;                         // 0x17c
    IModelResourceCallback* mCallback;  // 0x180
    u8 _188[0x1d4 - 0x188];             // 0x188
    u8 mBufferNum;                      // 0x1d4
};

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
