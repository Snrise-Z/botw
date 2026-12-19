#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadBitFlag.h>
#include <thread/seadAtomic.h>

#include <common/aglGPUMemAddr.h>

#include <nn/g3d/g3d_ResModelData.h>
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelAutoAnimation.h"

namespace sead {
class Heap;
}

namespace nn::g3d {
class ResModel;
}

namespace gsys {

class G3dResMaterialEx;
class G3dResShapeEx;
class IModelResourceCallback;
class MemBuffer;
class ModelNW;
class ModelResource;
class ModelShaderArchive;

/// A model resource extension that wraps a single model from a .bfres file.
class G3dResModelEx : public sead::hostio::Node {
public:
    G3dResModelEx();
    virtual ~G3dResModelEx();

    /// Returns the memory needed to hold a model extension and all of its materials and shapes.
    static u64 calcRequiredMemorySize(const nn::g3d::ResModel* res_model);

    void initialize(ModelResource* resource, nn::g3d::ResModel* res_model, MemBuffer* buffer,
                    sead::Heap* heap1, sead::Heap* heap2);
    void update(ModelNW* model, const ModelShaderArchive* archive, sead::BitFlag<u32> flag,
                IModelResourceCallback* callback, sead::Heap* heap);
    u64 setDisplayListMemory(agl::GPUMemAddr<u8> addr, u64 size);
    void updateMaterial(int index, ModelNW* model, sead::BitFlag<u32> flag,
                        IModelResourceCallback* callback, sead::Heap* heap);
    void updateShaderKey(int index);
    u8 getBufferNum() const;
    void countUpReferenceCounter();
    void countDownReferenceCounter();

    /// The material extensions of the wrapped model.
    G3dResMaterialEx* getMaterials() const { return mMaterials; }
    /// The model resource the extension wraps.
    nn::g3d::ResModel* getResModel() const { return mResModel; }
    u32 getDisplayListSize() const { return mDisplayListSize; }
    u32 getMaterialSize() const { return mMaterialSize; }

    /// Returns the name of the wrapped model. The name in the file is prefixed with a two byte
    /// length, so the prefix is skipped.
    const char* getName() const {
        return *reinterpret_cast<const char* const*>(reinterpret_cast<const u8*>(mResModel) +
                                                     0x10) +
               2;
    }

private:
    friend class ModelResourceMgr;

    nn::g3d::ResModelData* getResModelData() const {
        return reinterpret_cast<nn::g3d::ResModelData*>(mResModel);
    }

    ModelResource* mResource;                    // 0x08
    nn::g3d::ResModel* mResModel;                // 0x10
    G3dResMaterialEx* mMaterials;                // 0x18
    G3dResShapeEx* mShapes;                      // 0x20
    ModelAutoAnimation::InitArg mAutoAnimation;  // 0x28
    sead::Atomic<u32> mReferenceCounter;         // 0x3e0
    u32 mDisplayListSize;                        // 0x3e4
    u32 mMaterialSize;                           // 0x3e8
    u8 _3ec[0x4];                                // 0x3ec
};
KSYS_CHECK_SIZE_NX150(G3dResModelEx, 0x3f0);

}  // namespace gsys
