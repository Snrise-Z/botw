#pragma once

#include <basis/seadTypes.h>
#include <environment/aglEnvObj.h>

namespace agl::fx {

/// Base class of the occluded effects (Ofx) managed by OccludedEffectMgr.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the interface the decompiled callers need.
class OfxBase : public agl::env::EnvObj {
public:
    void setEnable(bool enable);
    void loadPresetByIndex(int index, bool force);
};

}  // namespace agl::fx
