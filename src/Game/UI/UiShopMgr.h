#pragma once

#include <heap/seadDisposer.h>

namespace ksys::act {
class Actor;
}

namespace uking::ui {

/// Manages the shop UI and the actor that is currently acting as the shop clerk.
class UiShopMgr {
    SEAD_SINGLETON_DISPOSER(UiShopMgr)
public:
    virtual ~UiShopMgr();

    /// Sets the actor that the shop UI should talk to.
    void setClerkActor(ksys::act::Actor* actor);
    /// Clears the shop UI's clerk actor.
    void resetClerkActor();
};

// Mirrors the body SEAD_SINGLETON_DISPOSER_IMPL would generate for UiShopMgr. It is defined inline
// here because UiShopMgr has no .cpp of its own yet, and the macro also emits createInstance /
// deleteInstance, which would be compiled with an incomplete UiShopMgr.
[[gnu::used]] inline UiShopMgr::SingletonDisposer_::~SingletonDisposer_() {
    if (this == sStaticDisposer) {
        sStaticDisposer = nullptr;
        sInstance->~UiShopMgr();
        sInstance = nullptr;
    }
}

}  // namespace uking::ui
