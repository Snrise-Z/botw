#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Graphics/aglFxRadialBlur.h"
#include "KingSystem/Utils/Types.h"
#include "gsys/gsysEffectPlaceMentCallbackMgr.h"
#include "gsys/gsysEffectRadialBlurData.h"

namespace sead {
class Heap;
}

namespace gsys {

class ParticleScene;

/// Sets the radial blurs of a particle scene from the registered placements.
class EffectRadialBlurMgr : public EffectPlaceMentCallbackMgr<EffectRadialBlurData> {
public:
    KSYS_ALWAYS_INLINE EffectRadialBlurMgr(sead::Heap* heap)
        : EffectPlaceMentCallbackMgr<EffectRadialBlurData>(3, 8, heap) {}
    virtual ~EffectRadialBlurMgr();

    void setRadialBlur(ParticleScene* scene, agl::fx::RadialBlur& radialBlur);
};
KSYS_CHECK_SIZE_NX150(EffectRadialBlurMgr, 0x28);

}  // namespace gsys
