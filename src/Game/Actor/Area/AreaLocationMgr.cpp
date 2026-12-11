#include "Game/Actor/Area/AreaLocationMgr.h"

namespace uking {

AreaLocationMgr* AreaLocationMgr::sInstance = nullptr;
AreaLocationMgr::SingletonDisposer_* AreaLocationMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor and its deleting variant are the only parts of the manager
// that are decompiled so far; the remaining type layout is still unknown, so the disposer is
// instantiated here without the SEAD_SINGLETON_DISPOSER_IMPL helpers.
AreaLocationMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        AreaLocationMgr::sInstance->~AreaLocationMgr();
        AreaLocationMgr::sInstance = nullptr;
    }
}

}  // namespace uking
