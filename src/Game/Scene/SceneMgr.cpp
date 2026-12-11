#include "Game/Scene/SceneMgr.h"

namespace uking {

SceneMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~SceneMgr();
        sInstance = nullptr;
    }
}

SceneMgr* SceneMgr::sInstance = nullptr;
SceneMgr::SingletonDisposer_* SceneMgr::SingletonDisposer_::sStaticDisposer = nullptr;

}  // namespace uking
