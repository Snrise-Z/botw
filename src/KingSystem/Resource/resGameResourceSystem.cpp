#include "KingSystem/Resource/resGameResourceSystem.h"

namespace ksys::res {

SEAD_SINGLETON_DISPOSER_IMPL(GameResourceSystem)

ScopedCompactionPauser::ScopedCompactionPauser() {
    GameResourceSystem::instance()->pauseCompaction();
}

ScopedCompactionPauser::~ScopedCompactionPauser() {
    GameResourceSystem::instance()->resumeCompaction();
}

}  // namespace ksys::res
