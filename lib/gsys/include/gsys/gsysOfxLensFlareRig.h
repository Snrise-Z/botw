#pragma once

#include <environment/aglEnvObj.h>
#include "KingSystem/Graphics/aglFxOfxBase.h"

namespace gsys {

// TODO
class OfxLensFlareRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

// TODO
// In the original this derives from agl::fx::OfxLensFlare; the inherited effect interface is
// declared here directly because the agl stub does not model that base yet.
class OfxLensFlareImpl : public agl::fx::OfxBase {
public:
    // TODO
    class Preset {
    public:
        static const agl::env::TypeInfo* sTypeInfo;
    };

    static const agl::env::TypeInfo* sTypeInfo;
};

// TODO
class OfxLargeLensFlareRig {
public:
    static const agl::env::TypeInfo* sTypeInfo;
};

// TODO
// In the original this derives from agl::fx::OfxLensFlare; the inherited effect interface is
// declared here directly because the agl stub does not model that base yet.
class OfxLargeLensFlareImpl : public agl::fx::OfxBase {
public:
    // TODO
    class Preset {
    public:
        static const agl::env::TypeInfo* sTypeInfo;
    };

    static const agl::env::TypeInfo* sTypeInfo;
};

}  // namespace gsys
