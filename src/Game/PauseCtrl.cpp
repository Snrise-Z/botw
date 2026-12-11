#include "Game/PauseCtrl.h"

namespace uking {

PauseCtrl::~PauseCtrl() = default;

PauseCtrl::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        PauseCtrl::sInstance->~PauseCtrl();
        PauseCtrl::sInstance = nullptr;
    }
}

PauseCtrl* PauseCtrl::sInstance = nullptr;
PauseCtrl::SingletonDisposer_* PauseCtrl::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
