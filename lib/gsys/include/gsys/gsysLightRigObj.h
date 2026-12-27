#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>

#include "gsys/gsysIModelRigObj.h"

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
    // Rig objects report their own type and EnvObj, not the intermediate light type.
    SEAD_RTTI_OVERRIDE(LightRigObj, agl::env::EnvObj)

    static const agl::env::TypeInfo* sTypeInfo;

    void updateFromModel(ModelUnit* unit, u32 flags, f32 value) override;
    s32 getTypeID() const override;

    /// The rig this object belongs to.
    LightRig<T>* getRig() const { return mRig; }

    sead::ListNode mListNode;
    LightRig<T>* mRig;
    s16 mBoneIndex = -1;
    u32 mPhaseA = 0;
    // LightResMgr::free resets phase A but preserves phase B across bindings.
    u32 mPhaseB;
    s16 mDrawFlags = -1;
    s16 mPrevDrawFlags = 0;
};

}  // namespace gsys
