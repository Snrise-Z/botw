#pragma once

#include "KingSystem/Utils/Types.h"

namespace ksys::world {

/// The state of the automatic wind. It picks a wind direction and speed over time.
class WindState {
public:
    virtual ~WindState() = default;

    bool _8;  // 0x08
    s32 _c;   // 0x0c
    f32 _10;  // 0x10
    f32 _14;  // 0x14
    f32 _18;  // 0x18
    f32 _1c;  // 0x1c
    f32 _20;  // 0x20
};
KSYS_CHECK_SIZE_NX150(WindState, 0x28);

}  // namespace ksys::world
