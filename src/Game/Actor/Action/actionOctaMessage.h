#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/AI/aiAirOctaDataMgr.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// The user data of the control message (0x080000c8) that AirOctaMgr sends to the octas it
/// manages. The first word tells the receiver what to do; the pointer at 0x08 refers to the
/// shared octa data.
struct OctaMessage {
    /* 0x00 */ u32 mMessageKind{};
    /* 0x04 */ u32 _4;
    /* 0x08 */ AirOctaDataMgr::AirOctaData* mData{};
    /* 0x10 */ u32 mParam{};
    /* 0x14 */ f32 mValue{};
    /* 0x18 */ u8 _18[0x10]{};
};
KSYS_CHECK_SIZE_NX150(OctaMessage, 0x28);

}  // namespace uking::action
