#include "KingSystem/System/ControllerEnableMgr.h"

namespace uking {

ControllerEnableMgr* ControllerEnableMgr::sInstance = nullptr;
ControllerEnableMgr::SingletonDisposer_* ControllerEnableMgr::SingletonDisposer_::sStaticDisposer =
    nullptr;

// The singleton disposer destructor is the only part of the manager that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
ControllerEnableMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~ControllerEnableMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
