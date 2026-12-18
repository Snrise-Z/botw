#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>

#include "gsys/gsysIModelRigObj.h"
#include "gsys/gsysModelRigRttiBase.h"

namespace gsys {

class MaskedSpotLight;
class ModelUnit;
class PointLight;
class SpotLight;

template <typename T>
class LightRig;

/// The runtime instance of a light rig: it is bound to a bone of a model unit and gets its light
/// parameters from it.
template <typename T>
class LightRigObj : public T, public IModelRigObj {
public:
    SEAD_RTTI_OVERRIDE(LightRigObj, ModelRigRttiBase)

    static const agl::env::TypeInfo* sTypeInfo;

    void updateFromModel(ModelUnit* unit, u32 flags, f32 value) override;
    s32 getTypeID() const override;

    /// The rig this object belongs to.
    LightRig<T>* getRig() const { return static_cast<LightRig<T>*>(mRig); }
};

}  // namespace gsys
