#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>
#include <environment/aglEnvObj.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"
#include "gsys/gsysLightRigObj.h"

namespace gsys {

// TODO
class MaskedSpotLight : public agl::env::EnvObj {
public:
    static const agl::env::TypeInfo* sTypeInfo;

    /* 0x10a */ u8 _10a[6];
    /* 0x110 */ u8 _110[0x1d0];
    /* 0x2e0 */ sead::Vector3f mPosition;
    /* 0x2ec */ u8 _2ec[0x1c];
    /* 0x308 */ sead::Vector3f mDirection;
    /* 0x314 */ u8 _314[0x1c];
    /* 0x330 */ f32 mAngle;
    /* 0x334 */ u8 _334[0x1c];
    /* 0x350 */ f32 mLength;
    /* 0x354 */ u8 _354[0x1c];
    /* 0x370 */ sead::Color4f mDiffuseColor;
    /* 0x380 */ u8 _380[0x18];
    /* 0x398 */ sead::Color4f mSpecularColor;
    /* 0x3a8 */ u8 _3a8[0x38];
    /* 0x3e0 */ f32 mIntensity;
    /* 0x3e4 */ u8 _3e4[0x1c];
    /* 0x400 */ f32 mDistDamp;
    /* 0x404 */ u8 _404[0x1c];
    /* 0x420 */ bool mEnable;
    /* 0x421 */ u8 _421[0x27];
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
