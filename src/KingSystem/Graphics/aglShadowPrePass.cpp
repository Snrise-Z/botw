#include "KingSystem/Graphics/aglShadowPrePass.h"

namespace agl::sdw {

ShadowPrePass::Context::Context() {}

// NON_MATCHING: the register allocation and the stack frame differ (the original keeps one more
// member address live across the calls); the order of the destructor calls is identical.
ShadowPrePass::Context::~Context() {}

}  // namespace agl::sdw
