#include "Game/OnUiActorMgr.h"

namespace uking {

OnUiActorMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~OnUiActorMgr();
        sInstance = nullptr;
    }
}

OnUiActorMgr* OnUiActorMgr::sInstance = nullptr;
OnUiActorMgr::SingletonDisposer_* OnUiActorMgr::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
