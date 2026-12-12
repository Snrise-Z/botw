#include "Game/Actor/Player/actPlayerCarryBoxMgr.h"

namespace uking {

PlayerCarryBoxMgr* PlayerCarryBoxMgr::sInstance = nullptr;
PlayerCarryBoxMgr::SingletonDisposer_* PlayerCarryBoxMgr::SingletonDisposer_::sStaticDisposer =
    nullptr;

PlayerCarryBoxMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~PlayerCarryBoxMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
