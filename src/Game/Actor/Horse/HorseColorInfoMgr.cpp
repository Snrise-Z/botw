#include "Game/Actor/Horse/HorseColorInfoMgr.h"

namespace uking {

HorseColorInfoMgr* HorseColorInfoMgr::sInstance = nullptr;
HorseColorInfoMgr::SingletonDisposer_* HorseColorInfoMgr::SingletonDisposer_::sStaticDisposer =
    nullptr;

HorseColorInfoMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~HorseColorInfoMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
