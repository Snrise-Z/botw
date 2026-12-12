#include "Game/Actor/actLastBossMgr.h"

namespace uking {

LastBossMgr* LastBossMgr::sInstance = nullptr;
LastBossMgr::SingletonDisposer_* LastBossMgr::SingletonDisposer_::sStaticDisposer = nullptr;

LastBossMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~LastBossMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
