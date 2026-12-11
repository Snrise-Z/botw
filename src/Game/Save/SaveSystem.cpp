#include "Game/Save/SaveSystem.h"

namespace uking {

SaveSystem* SaveSystem::sInstance = nullptr;
SaveSystem::SingletonDisposer_* SaveSystem::SingletonDisposer_::sStaticDisposer = nullptr;

SaveSystem::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~SaveSystem();
        sInstance = nullptr;
    }
}

}  // namespace uking
