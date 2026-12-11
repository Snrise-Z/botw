#include "Game/GameConfig.h"

namespace uking {

// SEAD_SINGLETON_DISPOSER_IMPL is not used yet: its generated createInstance depends on
// the full layout of GameConfig, which is not modelled yet.
GameConfig* GameConfig::sInstance = nullptr;
GameConfig::SingletonDisposer_* GameConfig::SingletonDisposer_::sStaticDisposer = nullptr;

GameConfig::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~GameConfig();
        sInstance = nullptr;
    }
}

}  // namespace uking
