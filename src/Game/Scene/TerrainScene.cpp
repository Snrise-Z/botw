#include "Game/Scene/TerrainScene.h"

namespace uking {

TerrainScene::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~TerrainScene();
        sInstance = nullptr;
    }
}

TerrainScene* TerrainScene::sInstance = nullptr;
TerrainScene::SingletonDisposer_* TerrainScene::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
