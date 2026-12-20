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
    ~ControllerRumbleAddon() override;

    bool calc() override;
    void startRumbleImpl_() override;
    void stopRumbleImpl_() override;

private:
    f32 mAmplitude;       // 0x40: current vibration amplitude
    u8 _44[0x4d - 0x44];  // 0x44: untouched by the code seen so far
    bool mIsActive;       // 0x4d
    u8 _4e[0x50 - 0x4e];  // 0x4e
    f32 mAmplitudeStep;   // 0x50: scaled per-frame amplitude increment
    u8 _54[0x58 - 0x54];  // 0x54: tail padding
};
KSYS_CHECK_SIZE_NX150(ControllerRumbleAddon, 0x58);

// The destructor is defined in the header so that clang can inline it into the destructors of the
// classes that embed or derive from this one, like in the original. The translation unit that owns
// the vtable expands it out of line so the standalone complete-object destructor is still emitted.
#ifndef CONTROLLER_RUMBLE_ADDON_EMIT_OUT_OF_LINE_DTOR
inline ControllerRumbleAddon::~ControllerRumbleAddon() = default;
#endif

}  // namespace ksys::frm
