#pragma once

#include <controller/seadControllerDefine.h>
#include <controller/seadPatternRumbleAddon.h>
#include <prim/seadRuntimeTypeInfo.h>

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

class Controller;

class ControllerRumbleAddon : public PatternRumbleAddon {
    SEAD_RTTI_OVERRIDE(ControllerRumbleAddon, PatternRumbleAddon)

public:
    ControllerRumbleAddon(Controller* controller, u16 value);
    ~ControllerRumbleAddon() override = default;

    bool calc() override;
    void startRumbleImpl_() override;
    void stopRumbleImpl_() override;

protected:
    u16 mValue;    // 0x38
    f32 mField3c;  // 0x3c
};

}  // namespace sead
