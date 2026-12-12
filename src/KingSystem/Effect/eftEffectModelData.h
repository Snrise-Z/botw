#pragma once

#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Resource/resModelTextureBinding.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::res {
class ModelResource;
}

namespace ksys::eft {

class EffectModelMgr;

/// Holds a registered effect model and the resource it was created from.
class EffectModelData {
public:
    /// Registers the effect model with the given name and resource. Returns whether it succeeded.
    bool addEffectModel(sead::Heap* heap, const char* name, res::ModelResource* model_res);

    /// Decrements the reference count, requesting the model to be deleted when it reaches zero.
    /// Returns the new reference count.
    s32 decRefCnt();

    /// Releases the effect model. Returns whether the model was actually freed.
    bool finalize();

    friend class EffectModelMgr;

private:
    u8 mIsUsed;                                // 0x00
    u8 mField01;                               // 0x01
    u8 _02[0x6];                               // 0x02
    sead::FixedSafeString<64> mName;           // 0x08
    s32 mRefCount;                             // 0x60
    s32 mNumModels;                            // 0x64
    sead::FixedSafeString<64> mModelNames[8];  // 0x68
    const char* mModelPaths[8];                // 0x328
    s32 mModelId;                              // 0x368
    u8 _36c[0x4];                              // 0x36c
    res::ModelTextureBinding mTextureBinding;  // 0x370
    res::ModelResource* mModelRes;             // 0x3a8
};

KSYS_CHECK_SIZE_NX150(EffectModelData, 0x3b0);

}  // namespace ksys::eft
