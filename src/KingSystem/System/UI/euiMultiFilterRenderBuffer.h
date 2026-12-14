#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace agl {
class RenderTargetColor;
class RenderTargetDepth;
}  // namespace agl

namespace eui {

/// Layout of the agl::RenderBuffer members that the multi filter uses. The agl header keeps the
/// render targets private, so they are described here.
class MultiFilterRenderBuffer {
public:
    u8 _0[0x20];                                    // 0x00
    agl::RenderTargetColor* mRenderTargetColor[8];  // 0x20
    agl::RenderTargetDepth* mRenderTargetDepth;     // 0x60
};
KSYS_CHECK_SIZE_NX150(MultiFilterRenderBuffer, 0x68);

}  // namespace eui
