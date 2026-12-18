#pragma once

#include <basis/seadTypes.h>

#include "xlink2/xlink2EventELink.h"

namespace ksys::xlink {

/// The line marker's two extra delay emit parameters at 0x74 and 0x78 of the delay emit
/// parameters. xlink2::EventELink::DelayEmitParam keeps the whole 0x68..0x80 region unnamed, so
/// model the layout up to the parameters to be able to name them.
struct LineMarkerExtraParam {
    /* 0x00 */ u8 _0[0x74];
    /* 0x74 */ f32 blend;
    /* 0x78 */ f32 length;
};

inline LineMarkerExtraParam* getLineMarkerExtraParam(xlink2::EventELink::DelayEmitParam* param) {
    return reinterpret_cast<LineMarkerExtraParam*>(param);
}

}  // namespace ksys::xlink
