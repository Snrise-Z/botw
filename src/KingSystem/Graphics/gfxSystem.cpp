#include "KingSystem/Graphics/gfxSystem.h"

namespace ksys::gfx {

// System::System() and System::~System() are postponed until the agl/gsys
// classes they construct and destroy (TextureSampler, DebugTexturePage, ...)
// are available; for now only the disposer and createInstance are emitted.
SEAD_SINGLETON_DISPOSER_IMPL(System)

}  // namespace ksys::gfx
