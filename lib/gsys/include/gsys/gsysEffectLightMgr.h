#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "gsys/gsysEffectLightData.h"
#include "gsys/gsysEffectPlaceMentCallbackMgr.h"

namespace sead {
class Heap;
}

namespace gsys {

class MaskedSpotLight;

/// Sets up the lights of every registered placement in a light pre-pass.
class EffectLightMgr : public EffectPlaceMentCallbackMgr<EffectLightData> {
public:
    EffectLightMgr(sead::Heap* heap) : EffectPlaceMentCallbackMgr<EffectLightData>(3, 0x80, heap) {}
    virtual ~EffectLightMgr();

    void setLight(int* numPointLights, int* numSpotLights, agl::lght::LightPrePass* light_pre_pass,
                  MaskedSpotLight* masked_spot_light);
};

}  // namespace gsys
