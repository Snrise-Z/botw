#include "Game/RadarMgr.h"

namespace uking {

RadarMgr* RadarMgr::sInstance = nullptr;
RadarMgr::SingletonDisposer_* RadarMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of RadarMgr that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
RadarMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~RadarMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
