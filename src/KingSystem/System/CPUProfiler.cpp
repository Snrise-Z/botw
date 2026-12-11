#include "KingSystem/System/CPUProfiler.h"

namespace ksys {

CPUProfiler* CPUProfiler::sInstance = nullptr;
CPUProfiler::SingletonDisposer_* CPUProfiler::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet and would not match.
CPUProfiler::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        CPUProfiler::sInstance->~CPUProfiler();
        CPUProfiler::sInstance = nullptr;
    }
}

}  // namespace ksys
