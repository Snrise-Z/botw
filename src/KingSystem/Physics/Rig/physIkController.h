#pragma once

#include "KingSystem/Physics/Rig/physIkControllerBase.h"

namespace ksys::phys {

/// Destroys an IK controller and releases the memory it owns.
/// The body (0x7100e97d8c) has not been decompiled yet; only its signature is known, and the
/// generic name is a guess (Player destroys each of its three IK controllers with a different
/// function).
void destroyIkController(IkControllerBase* controller);

}  // namespace ksys::phys
