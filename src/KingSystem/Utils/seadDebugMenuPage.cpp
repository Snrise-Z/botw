#include "KingSystem/Utils/seadDebugMenuPage.h"

#include "KingSystem/Utils/seadDebugMenuItem.h"
#include "KingSystem/Utils/seadDebugMenuSkinBase.h"

namespace sead {

DebugMenuSkinBase::~DebugMenuSkinBase() = default;

template class DebugMenuPage<DebugMenuItem>;

}  // namespace sead
