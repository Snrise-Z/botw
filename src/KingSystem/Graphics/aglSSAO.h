#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace agl::sdw {

/// A screen space ambient occlusion buffer.
///
/// The real class lives in Nintendo's agl library, which is not part of this repository, so it is
/// declared here with just the members and interface the decompiled callers need.
class SSAO : public agl::utl::IParameterIO {
public:
    SSAO();
    void initialize(int cascade_num, sead::Heap* heap);

private:
    u8 _1d0[0x7a0 - 0x1d0];

public:
    agl::utl::IParameterObj mParamObj;  // 0x7a0

private:
    u8 _7d0[0x9f8 - 0x7d0];
};

KSYS_CHECK_SIZE_NX150(SSAO, 0x9f8);

}  // namespace agl::sdw
