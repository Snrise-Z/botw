#include "Game/Actor/System/actMotorcycleMgr.h"

namespace uking {

MotorcycleMgr* MotorcycleMgr::sInstance = nullptr;
MotorcycleMgr::SingletonDisposer_* MotorcycleMgr::SingletonDisposer_::sStaticDisposer = nullptr;

MotorcycleMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~MotorcycleMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
