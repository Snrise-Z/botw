#include "Game/Actor/System/actWolfLinkMgr.h"

namespace uking {

WolfLinkMgr* WolfLinkMgr::sInstance = nullptr;
WolfLinkMgr::SingletonDisposer_* WolfLinkMgr::SingletonDisposer_::sStaticDisposer = nullptr;

WolfLinkMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~WolfLinkMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking
