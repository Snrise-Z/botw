#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadMatrix.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Graphics/aglUniformBlock.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysModelEnum.h"

namespace sead {
class Heap;
}

namespace gsys {

/// The shared model resources (uniform block declarations, naming helpers, ...).
///
/// Only the parts needed by the decompiled gsys::ModelDrawObj code are modelled so far.
class ModelSharedResource {
    SEAD_SINGLETON_DISPOSER(ModelSharedResource)

public:
    ModelSharedResource();
    virtual ~ModelSharedResource();

    /// Declares and creates the uniform blocks used for the shared model parameters.
    void initialize(sead::Heap* heap);

    static sead::SafeString getRenderInfoEnvObjSetName();
    static sead::SafeString getRenderInfoLightName(ModelEnum::LightMapType type);
    static sead::SafeString getRenderInfoPassName();
    static sead::SafeString getRenderInfoBoolName(ModelEnum::RenderInfoBool type);
    static sead::SafeString getRenderInfoStateName(ModelEnum::RenderInfoState type);
    static sead::SafeString getRenderStateModeName(ModelEnum::RenderStateMode type);
    static sead::SafeString getDisplayFaceTypeName(ModelEnum::DisplayFaceType type);
    static sead::SafeString getBlendModeName(ModelEnum::BlendMode type);
    static sead::SafeString getRenderInfoPriorityHintName();
    static sead::SafeString getRenderInfoPriorityName();
    static sead::SafeString getPassTypeName(ModelEnum::PassType type);

    /// Returns the priority hint whose name matches \a name, or PriorityHintType::None.
    static ModelEnum::PriorityHintType getPriorityHintType(const sead::SafeString& name);

    /// Returns whether the render info boolean named \a name is set to "1".
    static bool isRenderInfoBoolEnabled(const sead::SafeString& name);

    agl::UniformBlock mBlock0;  // 0x028
    agl::UniformBlock mBlock1;  // 0x0a0
    agl::UniformBlock mBlock2;  // 0x118
    /// The uniform block that holds the per-instance data of the model draw objects.
    agl::UniformBlock mInstanceUBO;  // 0x190
    agl::UniformBlock mBlock4;       // 0x208
    u8 _280[0x8];                    // 0x280

private:
    /// Default transform that is written to the instance uniform block.
    static sead::Matrix34f sDefaultMtx;
};

KSYS_CHECK_SIZE_NX150(ModelSharedResource, 0x288);

}  // namespace gsys
