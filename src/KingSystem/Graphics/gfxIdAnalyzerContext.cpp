#include "KingSystem/Graphics/gfxIdAnalyzerContext.h"

namespace ksys::gfx {

// NON_MATCHING: the original destroys the RenderTargetColor/RenderTargetDepth members through
// their out-of-line destructors, which destroy the NVNtexture_ that they inherit from
// agl::TextureData; lib/agl stores that NVNtexture_ in untyped padding and treats those classes as
// trivially destructible, so the textures are modelled directly in RenderTarget and destroyed in
// place instead. The result is equivalent; the remaining differences are the call targets and
// instruction scheduling only.
IdAnalyzerContext::~IdAnalyzerContext() = default;

}  // namespace ksys::gfx
