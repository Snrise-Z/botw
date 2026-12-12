#include "KingSystem/System/ControllerEnableRequester.h"

namespace uking {

ControllerEnableRequester* ControllerEnableRequester::sInstance = nullptr;
ControllerEnableRequester::SingletonDisposer_*
    ControllerEnableRequester::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the requester that is decompiled so far;
// the rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
ControllerEnableRequester::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~ControllerEnableRequester();
        sInstance = nullptr;
    }
}

}  // namespace uking
