#include "Game/GameOverPosMgr.h"

namespace uking {

GameOverPosMgr* GameOverPosMgr::sInstance = nullptr;
GameOverPosMgr::SingletonDisposer_* GameOverPosMgr::SingletonDisposer_::sStaticDisposer = nullptr;

// The singleton disposer destructor and its deleting variant are the only parts of the manager that
// are decompiled so far; createInstance()/deleteInstance() and GameOverPosMgr's own destructor are
// still unimplemented, so the disposer is defined here without SEAD_SINGLETON_DISPOSER_IMPL.
GameOverPosMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        GameOverPosMgr::sInstance->~GameOverPosMgr();
        GameOverPosMgr::sInstance = nullptr;
    }
}

}  // namespace uking
