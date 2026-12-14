#pragma once

#include <basis/seadTypes.h>

#include <gsys/gsysEffectPlaceMentCallbackMgr.h>
#include <gsys/gsysEffectRadialBlurData.h>
#include "KingSystem/Utils/Types.h"

namespace agl::fx {
class RadialBlur;
}

namespace gsys {

class ParticleScene;

/// Sets the radial blurs of a particle scene from the registered placements.
class EffectRadialBlurMgr : public EffectPlaceMentCallbackMgr<EffectRadialBlurData> {
public:
    EffectRadialBlurMgr() = default;
    virtual ~EffectRadialBlurMgr();

    void setRadialBlur(ParticleScene* scene, agl::fx::RadialBlur& radialBlur);

private:
    /// Number of placements to process for each effect category.
    /* 0x18 */ s32 mPlacementCounts[3];
};
KSYS_CHECK_SIZE_NX150(EffectRadialBlurMgr, 0x28);

}  // namespace gsys
