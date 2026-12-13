#include "KingSystem/Chemical/chmSystem.h"

#include "KingSystem/Chemical/chmSystemConfig.h"

namespace ksys::chm {

System::~System() {
    mWorlds.freeBuffer();
    SystemConfig::deleteInstance();
}

SEAD_SINGLETON_DISPOSER_IMPL(System)

}  // namespace ksys::chm
