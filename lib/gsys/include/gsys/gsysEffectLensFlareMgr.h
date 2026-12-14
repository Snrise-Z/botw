#pragma once

#include <basis/seadTypes.h>
#include <gfx/seadColor.h>
#include <math/seadVector.h>

#include <gsys/gsysEffectPlaceMentCallbackMgr.h>

namespace agl::fx {
class OccludedEffectMgr;
}

namespace gsys {

/// One lens flare placement: the preset to use and the parameters it is applied with.
struct EffectLensFlareData {
    /* 0x00 */ s32 mPresetIndex;
    /* 0x04 */ sead::Color4f mColor;
    /* 0x14 */ sead::Vector3f mPosition;
    /* 0x20 */ sead::Vector2f mSize;
    /* 0x28 */ f32 mIntensity;
};
static_assert(sizeof(EffectLensFlareData) == 0x2c, "EffectLensFlareData size mismatch");

/// Sets the lens flares of an occluded effect manager from the registered placements.
class EffectLensFlareMgr : public EffectPlaceMentCallbackMgr<EffectLensFlareData> {
public:
    EffectLensFlareMgr() = default;
    virtual ~EffectLensFlareMgr();

    void setLensFlare(agl::fx::OccludedEffectMgr& mgr);

private:
    /* 0x18 */ s32 mNumPlacements0;
    /* 0x1c */ s32 mNumPlacements1;
    /* 0x20 */ s32 mNumPlacements2;
};

}  // namespace gsys
