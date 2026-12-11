#include "KingSystem/Movie/MovieDecoderMgrMaybe.h"

namespace ksys {

MovieDecoderMgrMaybe* MovieDecoderMgrMaybe::sInstance = nullptr;
MovieDecoderMgrMaybe::SingletonDisposer_*
    MovieDecoderMgrMaybe::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor is the only part of the manager that is decompiled so far; the
// rest of the type layout is still unknown, so the disposer is instantiated here without the
// SEAD_SINGLETON_DISPOSER_IMPL helpers.
MovieDecoderMgrMaybe::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~MovieDecoderMgrMaybe();
        sInstance = nullptr;
    }
}

}  // namespace ksys
