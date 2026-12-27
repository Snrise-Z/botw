#pragma once

#include <effect/aglFxOfxLensFlare.h>
#include <environment/aglEnvObj.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"

namespace gsys {

class OfxLensFlareImpl : public agl::fx::OfxLensFlare {
public:
    class Preset : public agl::fx::OfxLensFlare::Preset {
    public:
        SEAD_RTTI_OVERRIDE(OfxLensFlareImpl::Preset, agl::fx::OfxLensFlare::Preset)

        s32 getTypeID() const override;
        s32 getMaxElementNum() const override;

        static const agl::env::TypeInfo* sTypeInfo;
    };
    KSYS_CHECK_SIZE_NX150(Preset, 0x3a8);

    ~OfxLensFlareImpl() override;

    // Unlike the preset, the effect's RTTI chain goes directly to OfxBase.
    SEAD_RTTI_OVERRIDE(OfxLensFlareImpl, agl::fx::OfxBase)

    s32 getTypeID() const override;
    s32 getMaxElementNum() const override;

    static const agl::env::TypeInfo* sTypeInfo;
};
KSYS_CHECK_SIZE_NX150(OfxLensFlareImpl, 0x1518);

}  // namespace gsys
