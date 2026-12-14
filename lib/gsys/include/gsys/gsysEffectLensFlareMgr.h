#pragma once

#include <basis/seadTypes.h>

#include <gsys/gsysEffectLensFlareData.h>
#include <gsys/gsysEffectPlaceMentCallbackMgr.h>

namespace sead {
class Heap;
}

namespace agl::fx {
class OccludedEffectMgr;
}

namespace gsys {

/// Sets the lens flares of an occluded effect manager from the registered placements.
class EffectLensFlareMgr : public EffectPlaceMentCallbackMgr<EffectLensFlareData> {
public:
    EffectLensFlareMgr(sead::Heap* heap)
        : EffectPlaceMentCallbackMgr<EffectLensFlareData>(3, 0x40, heap) {}
    virtual ~EffectLensFlareMgr();

    void setLensFlare(agl::fx::OccludedEffectMgr& mgr);
};

}  // namespace gsys
