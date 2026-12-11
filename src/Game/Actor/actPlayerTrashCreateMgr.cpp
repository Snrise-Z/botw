#include "Game/Actor/actPlayerTrashCreateMgr.h"

namespace uking {

CreatePlayerTrashActorMgr* CreatePlayerTrashActorMgr::sInstance = nullptr;
CreatePlayerTrashActorMgr::SingletonDisposer_*
    CreatePlayerTrashActorMgr::SingletonDisposer_::sStaticDisposer = nullptr;

CreatePlayerTrashActorMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~CreatePlayerTrashActorMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
