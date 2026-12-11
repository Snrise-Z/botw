#include "KingSystem/System/MaskController.h"

namespace uking {

MaskController* MaskController::sInstance = nullptr;
MaskController::SingletonDisposer_* MaskController::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the manager that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
MaskController::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~MaskController();
        sInstance = nullptr;
    }
}

}  // namespace uking
