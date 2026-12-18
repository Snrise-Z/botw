#pragma once

#include <basis/seadTypes.h>

#include "xlink2/xlink2Event.h"

namespace ksys::xlink {

/// The SLink event parameters that follow the xlink2::Event base. xlink2::EventSLink keeps them
/// private, so model the ones that control the sound's volume and pitch here.
struct SLinkEventParams {
    /* 0x00 */ u16 bitFlag1;
    /* 0x02 */ u16 bitFlag2;
    /* 0x04 */ f32 volumeScale;
    /* 0x08 */ f32 volumeTvScale;
    /* 0x0c */ f32 pitchScale;
};

inline SLinkEventParams* getSLinkEventParams(xlink2::Event* event) {
    return reinterpret_cast<SLinkEventParams*>(reinterpret_cast<u8*>(event) +
                                               sizeof(xlink2::Event));
}

}  // namespace ksys::xlink
