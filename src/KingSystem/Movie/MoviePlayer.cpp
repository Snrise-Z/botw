#include "KingSystem/Movie/MoviePlayer.h"

namespace ksys {

// NON_MATCHING: the original destroys the agl::RenderTargetColor member through its out-of-line
// destructor, which destroys the NVNtexture_ that it inherits from agl::TextureData. lib/agl stores
// that NVNtexture_ in untyped padding and therefore treats agl::TextureData and
// agl::RenderTargetColor as trivially destructible, so here the texture is modelled directly and
// destroyed in place. The result is equivalent; only the immediate operand used to compute the
// destructor's argument differs.
SEAD_SINGLETON_DISPOSER_IMPL(MoviePlayer)

}  // namespace ksys
