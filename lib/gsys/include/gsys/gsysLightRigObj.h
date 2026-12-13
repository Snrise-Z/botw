#pragma once

#include <environment/aglEnvObj.h>

#include "gsys/gsysIModelRigObj.h"

namespace gsys {

class MaskedSpotLight;
class PointLight;
class SpotLight;

// TODO: the base classes (agl::env::EnvObj and friends) have not been decompiled yet.
template <typename T>
class LightRigObj : public T {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    IModelRigObj mRigObj;  // sizeof(T)
};

}  // namespace gsys
