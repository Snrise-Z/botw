#include "KingSystem/Mii/miiNetfp.h"

namespace ksys::mii {

Netfp::Netfp() : agl::utl::IParameterIO("netfp", 0) {}

// NON_MATCHING: clang keeps the ParameterBase vtable in a callee-saved register and destroys
// mBodyRotate with a flat 28-iteration loop instead of the original's unrolled 7x4 loop, which
// changes the frame layout and register allocation. The destroyed members are the same.
Netfp::~Netfp() = default;

}  // namespace ksys::mii
