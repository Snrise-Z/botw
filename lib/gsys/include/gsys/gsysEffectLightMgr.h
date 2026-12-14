#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglLightPrePass.h"
#include "KingSystem/Utils/Types.h"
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

    void setLight(s32* pointLightIndex, s32* spotLightIndex, agl::lght::LightPrePass* lightPrePass,
                  MaskedSpotLight* maskedSpotLight);
};
KSYS_CHECK_SIZE_NX150(EffectLightMgr, 0x28);

}  // namespace gsys
