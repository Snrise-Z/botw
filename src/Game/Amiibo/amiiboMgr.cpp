#include "Game/Amiibo/amiiboMgr.h"

namespace uking {

AmiiboMgr* AmiiboMgr::sInstance = nullptr;
AmiiboMgr::SingletonDisposer_* AmiiboMgr::SingletonDisposer_::sStaticDisposer = nullptr;

AmiiboMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~AmiiboMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
