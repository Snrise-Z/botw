#pragma once

#include <basis/seadTypes.h>

#include <gsys/gsysEffectLightData.h>
#include <gsys/gsysEffectPlaceMentCallbackMgr.h>
#include "KingSystem/Utils/Types.h"

namespace agl::lght {
class LightPrePass;
}

namespace gsys {

class MaskedSpotLight;

/// Sets the lights of a light pre-pass from the registered placements.
class EffectLightMgr : public EffectPlaceMentCallbackMgr<EffectLightData> {
public:
    EffectLightMgr() = default;
    virtual ~EffectLightMgr();

    void setLight(s32* pointLightIndex, s32* spotLightIndex, agl::lght::LightPrePass* lightPrePass,
                  MaskedSpotLight* maskedSpotLight);

private:
    /// Number of placements to process for each effect category.
    /* 0x18 */ s32 mPlacementCounts[3];
};
KSYS_CHECK_SIZE_NX150(EffectLightMgr, 0x28);

}  // namespace gsys
