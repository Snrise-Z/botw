#include "Game/Scene/Resetter.h"

namespace uking {

Resetter* Resetter::sInstance = nullptr;
Resetter::SingletonDisposer_* Resetter::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the manager that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
Resetter::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~Resetter();
        sInstance = nullptr;
    }
}

}  // namespace uking
