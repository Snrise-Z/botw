#include "Game/RadarMgr.h"

namespace uking {

RadarMgr* RadarMgr::sInstance = nullptr;
RadarMgr::SingletonDisposer_* RadarMgr::SingletonDisposer_::sStaticDisposer = nullptr;

RadarMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~RadarMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
