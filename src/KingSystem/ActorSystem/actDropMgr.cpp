#include "KingSystem/ActorSystem/actDropMgr.h"

namespace ksys::act {

// NON_MATCHING: the entry cleanup loop is lowered as a pointer walk instead of a counted
// loop, and the stack frame is slightly smaller.
SEAD_SINGLETON_DISPOSER_IMPL(DropMgr)

DropMgr::EntryArray::EntryArray() = default;
DropMgr::EntryArray::~EntryArray() = default;

}  // namespace ksys::act
