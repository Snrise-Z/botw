#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include <utility/aglParameter.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::sdw {

/// A static depth shadow.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the members and interface the decompiled callers need.
class StaticDepthShadow {
public:
    struct CreateArg {
        CreateArg();

        s32 mWidth;            // 0x00
        s32 mDepthFormat;      // 0x04
        s32 mShadowMapFormat;  // 0x08
    };

    StaticDepthShadow();
    void initialize(const CreateArg& arg, sead::Heap* heap);

private:
    u8 _000[0xf60];

public:
    agl::utl::IParameterObj mParamObj;                          // 0xf60
    agl::utl::Parameter<sead::FixedSafeString<32>> mLightName;  // 0xf90

private:
    u8 _fe0[0xfe8 - 0xfe0];
};

KSYS_CHECK_SIZE_NX150(StaticDepthShadow, 0xfe8);

}  // namespace agl::sdw
