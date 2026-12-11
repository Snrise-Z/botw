#include "Game/Scene/GameSceneStatus.h"

namespace uking {

GameSceneStatus::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~GameSceneStatus();
        sInstance = nullptr;
    }
}

GameSceneStatus* GameSceneStatus::sInstance = nullptr;
GameSceneStatus::SingletonDisposer_* GameSceneStatus::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
