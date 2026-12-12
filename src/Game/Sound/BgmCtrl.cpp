#include "Game/Sound/BgmCtrl.h"

namespace uking {

// FIXME: use SEAD_SINGLETON_DISPOSER_IMPL once the rest of BgmCtrl has been decompiled.
BgmCtrl::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~BgmCtrl();
        sInstance = nullptr;
    }
}

BgmCtrl* BgmCtrl::sInstance = nullptr;
BgmCtrl::SingletonDisposer_* BgmCtrl::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
