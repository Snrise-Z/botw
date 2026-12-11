#include "Game/Actor/IceMakerMgr.h"

namespace uking {

// FIXME: use SEAD_SINGLETON_DISPOSER_IMPL once the rest of IceMakerMgr has been decompiled.
// The original inlines IceMakerMgr's constructor into createInstance, so the full class layout
// and constructor are required before createInstance can be emitted.
IceMakerMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        IceMakerMgr::sInstance->~IceMakerMgr();
        IceMakerMgr::sInstance = nullptr;
    }
}

IceMakerMgr* IceMakerMgr::sInstance = nullptr;
IceMakerMgr::SingletonDisposer_* IceMakerMgr::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
