#pragma once

#include <controller/seadController.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadControllerRumbleAddon.h"

namespace ksys::frm {

class ControllerRumbleAddon : public sead::ControllerRumbleAddon {
    SEAD_RTTI_OVERRIDE(ControllerRumbleAddon, sead::ControllerRumbleAddon)

public:
    ControllerRumbleAddon(sead::Controller* controller, u16 value);
    ~ControllerRumbleAddon() override = default;

private:
    u32 _40;              // 0x40
    u8 _44[0x4d - 0x44];  // 0x44
    u8 _4d;               // 0x4d
    u8 _4e[0x50 - 0x4e];  // 0x4e
    u32 _50;              // 0x50
    u32 _54;              // 0x54
};
KSYS_CHECK_SIZE_NX150(ControllerRumbleAddon, 0x58);

}  // namespace ksys::frm
