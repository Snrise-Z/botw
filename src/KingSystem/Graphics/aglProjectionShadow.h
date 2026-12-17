#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Types.h"

namespace agl::sdw {

/// The projection shadow of one shadow caster.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the members and interface the decompiled callers need.
class ProjectionShadow {
public:
    ProjectionShadow();

private:
    u8 _000[0x08];

public:
    agl::utl::IParameterIO mParamIO;  // 0x08

private:
    agl::TextureSampler mTextureSampler;  // 0x1d8
    u8 _348[0x398 - 0x348];

public:
    agl::utl::IParameterObj mParamObj;  // 0x398

private:
    u8 _3c8[0x500 - 0x3c8];
};

KSYS_CHECK_SIZE_NX150(ProjectionShadow, 0x500);

}  // namespace agl::sdw
