#include "KingSystem/Graphics/gfxSkyOcclusion.h"

namespace ksys::gfx {

SkyOcclusion::RenderTargets::RenderTargets() = default;

// NON_MATCHING: the same members are destroyed in the same order, but agl::RenderTargetColor and
// agl::RenderTargetDepth have implicit destructors in this repository, so theirs are inlined
// (destroying the contained texture) instead of being called out of line; register allocation also
// differs.
SkyOcclusion::~SkyOcclusion() = default;

}  // namespace ksys::gfx
