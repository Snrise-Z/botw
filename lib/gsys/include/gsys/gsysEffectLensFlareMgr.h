#pragma once

#include <basis/seadTypes.h>

#include <gsys/gsysEffectLensFlareData.h>
#include <gsys/gsysEffectPlaceMentCallbackMgr.h>

namespace agl::fx {
class OccludedEffectMgr;
}

namespace gsys {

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
