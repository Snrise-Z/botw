#include "KingSystem/System/GameTool.h"

#include <nn/os.h>

namespace ksys {

SEAD_SINGLETON_DISPOSER_IMPL(GameTool)

GameTool::GameTool() : mController(&mSeadController), mSeadController(0xc) {
    mLastTick = nn::os::GetSystemTick();
    mValue = 0.0f;
    _254 = false;
    _255 = false;
    _256 = false;
    _257 = false;
    _258 = true;
    _259 = false;
    mFrame = 0;
    _54 = 0;
    mSeadController.resetFlag0();
}

// The compiler-generated deleting destructor keeps the base class's vtable pointer store (inlined
// from the base destructor), whereas the original drops that dead store because the object is about
// to be freed. As with GameToolBase, that codegen-only difference is left unclaimed.
GameTool::~GameTool() = default;

const char* GameTool::getName() const {
    return "GameTool";
}

const char* GameTool::getJpName() const {
    return "ゲームツールです";
}

void GameTool::m11_null() {}

GameToolBase::~GameToolBase() {
#ifdef MATCHING_HACK_NX_CLANG
    asm("" ::: "memory");
#endif
}

}  // namespace ksys
