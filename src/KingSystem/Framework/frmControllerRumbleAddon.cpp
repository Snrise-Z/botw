#include "KingSystem/Framework/frmControllerRumbleAddon.h"

namespace ksys::frm {

ControllerRumbleAddon::~ControllerRumbleAddon() = default;

ControllerRumbleAddon::ControllerRumbleAddon(sead::Controller* controller, u16 value)
    : sead::ControllerRumbleAddon(controller, value), mAmplitude(0.0f), mIsActive(false),
      mAmplitudeStep(0.0f) {}

}  // namespace ksys::frm
