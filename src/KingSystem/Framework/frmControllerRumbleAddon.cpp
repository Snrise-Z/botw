#define CONTROLLER_RUMBLE_ADDON_EMIT_OUT_OF_LINE_DTOR
#include "KingSystem/Framework/frmControllerRumbleAddon.h"

namespace ksys::frm {

ControllerRumbleAddon::ControllerRumbleAddon(sead::Controller* controller, u16 value)
    : sead::ControllerRumbleAddon(controller, value), mAmplitude(0.0f), mIsActive(false),
      mAmplitudeStep(0.0f) {}

ControllerRumbleAddon::~ControllerRumbleAddon() = default;

}  // namespace ksys::frm
