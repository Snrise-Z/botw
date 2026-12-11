#include "KingSystem/System/GameTool.h"

namespace ksys {

GameTool* GameTool::sInstance = nullptr;
GameTool::SingletonDisposer_* GameTool::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the class that is decompiled so far; the
// rest of GameTool's layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers (which would also pull in createInstance/deleteInstance).
GameTool::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~GameTool();
        sInstance = nullptr;
    }
}

}  // namespace ksys
