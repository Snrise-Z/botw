#include "Game/RadarMgr.h"

namespace uking {

// NON_MATCHING: clang coalesces several adjacent zero-initialised members in the constructor body
// that createInstance inlines into wider, partially overlapping stores, and schedules the stores
// differently (0x1d0 vs 0x1c4 bytes). Every field offset and initialised value is identical.
SEAD_SINGLETON_DISPOSER_IMPL(RadarMgr)

}  // namespace uking
