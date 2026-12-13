#pragma once

#include <container/seadOffsetList.h>
#include <environment/aglEnvObj.h>

#include "gsys/gsysLightRigObj.h"

namespace gsys {

// TODO
class SpotLight {};

// TODO
class SpotLightRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    using Light = SpotLight;

    u8 _00[0x260];                                        // 0x000
    sead::OffsetList<LightRigObj<SpotLight>> mInstances;  // 0x260
};

}  // namespace gsys
