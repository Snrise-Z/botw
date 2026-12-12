#include "Game/GameConfig.h"

namespace uking {

// NON_MATCHING: createInstance inlines the constructor. Two adjacent one-byte flag stores are
// merged into a half-word store by clang, and the secondary IDisposer vtable lands 0x20 earlier in
// the vtable group because the sead::hostio::Node chain in this build has fewer virtuals than the
// original (sead is a submodule and not fully modelled yet). All field offsets and initialised
// values are identical.
SEAD_SINGLETON_DISPOSER_IMPL(GameConfig)

}  // namespace uking
