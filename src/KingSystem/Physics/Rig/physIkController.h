#pragma once

namespace ksys::phys {

class IkControllerBase;

/// Destroys an IK controller and releases the memory it owns.
void destroyIkController(IkControllerBase* controller);

}  // namespace ksys::phys
