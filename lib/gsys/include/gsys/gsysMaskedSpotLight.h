#pragma once

#include <environment/aglEnvObj.h>

#include "gsys/gsysLightRigObj.h"

namespace gsys {

// TODO
class MaskedSpotLight {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

// TODO
class MaskedSpotLightRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

extern template class LightRigObj<MaskedSpotLight>;

}  // namespace gsys
