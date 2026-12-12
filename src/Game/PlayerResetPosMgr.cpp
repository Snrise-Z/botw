#include "Game/PlayerResetPosMgr.h"

namespace uking {

PlayerResetPosMgr* PlayerResetPosMgr::sInstance = nullptr;
PlayerResetPosMgr::SingletonDisposer_* PlayerResetPosMgr::SingletonDisposer_::sStaticDisposer =
    nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet.
PlayerResetPosMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~PlayerResetPosMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
