#include <effect/aglFxOfxLensFlare.h>

namespace agl::fx {

// Flare elements upload their uniform blocks per view, not in the shared frame update.
void OfxLensFlare::updateGPUImpl_() {}

// The flare uses the base occlusion debug display without any additional geometry.
void OfxLensFlare::drawDebugImpl_(DrawContext*, int, const OfxBase::Context&) const {}

void OfxLensFlare::genMessageImpl_(sead::hostio::Context*) {}

void OfxLensFlare::listenPropertyEventImpl_(const sead::hostio::PropertyEvent*) {}

}  // namespace agl::fx
