#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include <effect/aglFxOfxLensFlare.h>
#include <environment/aglEnvObj.h>

namespace gsys {

/// The model-scene instance of the ordinary lens flare occluded effect.
class OfxLensFlareImpl : public agl::fx::OfxLensFlare {
public:
    /// The preset type of the ordinary lens flare.
    class Preset : public agl::fx::OfxLensFlare::Preset {
    public:
        static const agl::env::TypeInfo* sTypeInfo;
    };

    ~OfxLensFlareImpl() override;

    SEAD_RTTI_OVERRIDE(OfxLensFlareImpl, OfxLensFlare)

    s32 getTypeID() const override;
    s32 getMaxElementNum() const override;

    static const agl::env::TypeInfo* sTypeInfo;
};

}  // namespace gsys
