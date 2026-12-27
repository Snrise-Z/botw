#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace agl::lght {
class LocalLightMapObj;
}

namespace gsys {

class ModelNW;
class ModelScene;

/// The dynamic environment information of a model draw object.
///
/// Only the parts needed by the decompiled gsys::ModelDrawObj code are modelled so far.
class ModelDynamicEnvInfo : public sead::hostio::Node {
    friend class ModelNW;
    friend class ModelUnitDrawArray;

public:
    ModelDynamicEnvInfo();
    virtual ~ModelDynamicEnvInfo();

    /// Creates the local light map object of this model unless another model's light map object
    /// is referenced already.
    bool createLocalLightMapObj(sead::Heap* heap);
    /// Lets this model render with \a obj, the light map object of another model, while \a enabled
    /// is set; returns whether \a obj is referenced afterwards.
    bool setReferenceLocalLightMapObj(const agl::lght::LocalLightMapObj* obj, bool enabled);

    /// Resolves the model's light map and light probe state at \a pos and writes the per-instance
    /// uniform data \a dst is to be uploaded with.
    void calcWorld(ModelScene* scene, const sead::Vector3f& pos, bool update_env_info,
                   bool update_light_probe, ModelNW* model, void* dst);

    const agl::lght::LocalLightMapObj* getReferenceLocalLightMapObj() const {
        return mReferenceLocalLightMapObj;
    }

private:
    /// The local light map object owned by this dynamic environment info.
    agl::lght::LocalLightMapObj* mLocalLightMapObj;  // 0x08
    /// The local light map object of another model that this model refers to.
    const agl::lght::LocalLightMapObj* mReferenceLocalLightMapObj;  // 0x10
    /// Update requests: bit 1 is set while the light probe data has to be refreshed, bit 2 while
    /// the light map parameters have to be sent to the GPU.
    u8 mFlags;  // 0x18
    /// Index of the light map this model is assigned to; -1 while none is assigned.
    s8 mLightMapIndex;  // 0x19
};

KSYS_CHECK_SIZE_NX150(ModelDynamicEnvInfo, 0x20);

}  // namespace gsys
