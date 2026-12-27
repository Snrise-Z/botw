#include <sdw/aglShadowFrustum.h>

namespace agl::sdw {

// NON_MATCHING: Value-initializing the polytopes clears the array as a whole rather than
// emitting individual stores for each polygon buffer and face count.
ShadowFrustum::ShadowFrustum() : mPolytopes{}, mState(0), mDistance(0.0f) {}

}  // namespace agl::sdw
