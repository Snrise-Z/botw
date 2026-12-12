#include "Game/RuneMgr.h"

namespace uking {

RuneMgr* RuneMgr::sInstance = nullptr;
RuneMgr::SingletonDisposer_* RuneMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the manager that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
RuneMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~RuneMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
