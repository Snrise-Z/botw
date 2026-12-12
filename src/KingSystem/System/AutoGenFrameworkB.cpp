#include "KingSystem/System/AutoGenFrameworkB.h"

namespace ksys {

AutoGenFrameworkB* AutoGenFrameworkB::sInstance = nullptr;
AutoGenFrameworkB::SingletonDisposer_* AutoGenFrameworkB::SingletonDisposer_::sStaticDisposer =
    nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet and would not match.
AutoGenFrameworkB::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        AutoGenFrameworkB::sInstance->~AutoGenFrameworkB();
        AutoGenFrameworkB::sInstance = nullptr;
    }
}

}  // namespace ksys
