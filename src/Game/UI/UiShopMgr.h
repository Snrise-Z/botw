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

}  // namespace uking::ui
