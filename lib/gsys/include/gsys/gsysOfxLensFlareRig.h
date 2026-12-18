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

// TODO
class OfxLensFlareRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

/// The model-scene instance of the large lens flare occluded effect. It is the same as the
/// ordinary lens flare except that the flare ring may hold a larger number of elements.
class OfxLargeLensFlareImpl : public agl::fx::OfxLensFlare {
public:
    /// The preset type of the large lens flare.
    class Preset : public agl::fx::OfxLensFlare::Preset {
    public:
        static const agl::env::TypeInfo* sTypeInfo;
    };

    ~OfxLargeLensFlareImpl() override;

    SEAD_RTTI_OVERRIDE(OfxLargeLensFlareImpl, OfxLensFlare)

    s32 getTypeID() const override;
    s32 getMaxElementNum() const override;

    static const agl::env::TypeInfo* sTypeInfo;
};

// TODO
class OfxLargeLensFlareRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

}  // namespace gsys
