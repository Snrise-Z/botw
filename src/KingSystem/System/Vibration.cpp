#include "KingSystem/System/Vibration.h"

namespace ksys {

Vibration* Vibration::sInstance = nullptr;
Vibration::SingletonDisposer_* Vibration::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the manager that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
Vibration::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~Vibration();
        sInstance = nullptr;
    }
}

}  // namespace ksys
