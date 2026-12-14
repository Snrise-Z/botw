#pragma once

#include <environment/aglEnvObj.h>

#include "gsys/gsysIModelRigObj.h"

namespace gsys {

class MaskedSpotLight;
class PointLight;
class SpotLight;

template <typename T>
class LightRigObj : public T {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    /// Offset of the node used to link the object into a light rig's instance list.
    static constexpr size_t getListNodeOffset() {
        return offsetof(LightRigObj, mRigObj) + IModelRigObj::getListNodeOffset();
    }

    IModelRigObj mRigObj;  // sizeof(T)
};

}  // namespace gsys
