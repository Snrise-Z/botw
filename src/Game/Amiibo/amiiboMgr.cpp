#include "Game/Amiibo/amiiboMgr.h"

namespace uking {

// SEAD_SINGLETON_DISPOSER_IMPL also generates createInstance and deleteInstance. createInstance
// is not decompiled yet (its function list entry stays unchecked) because it inlines the
// constructor, which depends on the complete class layout.
SEAD_SINGLETON_DISPOSER_IMPL(AmiiboMgr)

}  // namespace uking
