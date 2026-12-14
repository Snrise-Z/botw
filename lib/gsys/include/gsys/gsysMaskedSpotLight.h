#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <environment/aglEnvObj.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysLightRigObj.h"

namespace gsys {

// TODO
class MaskedSpotLight : public agl::env::EnvObj {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    u8 _110[0x338];  // 0x110
};
KSYS_CHECK_SIZE_NX150(MaskedSpotLight, 0x448);

}  // namespace gsys

#include "gsys/gsysLightRigObj.h"

namespace gsys {

// TODO
class MaskedSpotLightRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    using Light = MaskedSpotLight;

    u8 _00[0x260];                                              // 0x000
    sead::OffsetList<LightRigObj<MaskedSpotLight>> mInstances;  // 0x260
};

extern template class LightRigObj<MaskedSpotLight>;

}  // namespace gsys
