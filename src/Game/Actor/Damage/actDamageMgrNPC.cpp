#include "Game/Actor/Damage/actDamageMgrNPC.h"

namespace uking::act {

// NON_MATCHING: the compiler omits the primary and secondary vtable pointer stores because the
// base destructors are trivial; only the message sender's vtable pointer is stored. The
// destruction itself is equivalent.
DamageMgrNPC::~DamageMgrNPC() = default;

}  // namespace uking::act
