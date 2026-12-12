#include "KingSystem/Framework/frmControllerRumbleAddon.h"

namespace ksys::frm {

ControllerRumbleAddon::ControllerRumbleAddon(sead::Controller* controller, u16 value)
    : sead::ControllerRumbleAddon(controller, value), _40(0), _4d(0), _50(0) {}

}  // namespace ksys::frm
