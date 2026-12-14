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

    IModelRigObj mRigObj;  // 0x330
};

}  // namespace gsys
