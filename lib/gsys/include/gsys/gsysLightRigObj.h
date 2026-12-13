#pragma once

#include <environment/aglEnvObj.h>

#include "gsys/gsysIModelRigObj.h"

namespace gsys {

class MaskedSpotLight;
class PointLight;
class SpotLight;

// TODO
template <typename T>
class LightRigObj {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    // The real base classes (agl::env::EnvObj and friends) have not been decompiled yet.
    u8 _00[0x330];         // 0x000
    IModelRigObj mRigObj;  // 0x330
};

extern template class LightRigObj<MaskedSpotLight>;
extern template class LightRigObj<PointLight>;
extern template class LightRigObj<SpotLight>;

}  // namespace gsys
