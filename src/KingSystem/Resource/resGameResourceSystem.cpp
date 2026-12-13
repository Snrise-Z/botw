#include "KingSystem/Resource/resGameResourceSystem.h"
#include "KingSystem/Resource/resCompactionMgr.h"

namespace ksys::res {

SEAD_SINGLETON_DISPOSER_IMPL(GameResourceSystem)

GameResourceSystem::~GameResourceSystem() {
    delete mCompactionMgr;
    mCompactionMgr = nullptr;
}

bool GameResourceSystem::init(const InitArg& arg) {
    alignas(8) bool out;
    mCompactionMgr = new (arg.heap) CompactionMgr;
    return mCompactionMgr->init(&out);
}

// The original leaves the call in ScopedCompactionPauser's constructor as a tail call; keep this
// out of line so clang does not inline it there.
__attribute__((noinline)) void GameResourceSystem::pauseCompaction() {
    mPauseCompaction = true;
    alignas(8) bool pause = true;
    mCompactionMgr->stopCompactionIfTooLong(&pause);
}

ScopedCompactionPauser::ScopedCompactionPauser() {
    GameResourceSystem::instance()->pauseCompaction();
}

ScopedCompactionPauser::~ScopedCompactionPauser() {
    GameResourceSystem::instance()->resumeCompaction();
}

}  // namespace ksys::res
