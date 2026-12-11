#include "Game/Amiibo/amiiboMgr.h"

namespace uking {

AmiiboMgr* AmiiboMgr::sInstance = nullptr;
AmiiboMgr::SingletonDisposer_* AmiiboMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet and would not match.
AmiiboMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~AmiiboMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
