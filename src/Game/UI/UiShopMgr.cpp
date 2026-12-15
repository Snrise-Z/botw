#include "Game/UI/UiShopMgr.h"

namespace uking::ui {

// Mirrors the body SEAD_SINGLETON_DISPOSER_IMPL would generate for UiShopMgr, but only the
// disposer's destructor is defined here: createInstance/deleteInstance are left to the translation
// unit that will implement the rest of the singleton (they would otherwise be compiled with an
// incomplete UiShopMgr and not match the original).
UiShopMgr::SingletonDisposer_* UiShopMgr::SingletonDisposer_::sStaticDisposer = nullptr;
UiShopMgr* UiShopMgr::sInstance = nullptr;

UiShopMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~UiShopMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking::ui
