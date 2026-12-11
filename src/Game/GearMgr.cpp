#include "Game/GearMgr.h"

namespace uking {

GearMgr* GearMgr::sInstance = nullptr;
GearMgr::SingletonDisposer_* GearMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// Hand-written expansion of SEAD_SINGLETON_DISPOSER_IMPL: the macro would also define
// createInstance/deleteInstance, which are not decompiled yet and would not match.
GearMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~GearMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
