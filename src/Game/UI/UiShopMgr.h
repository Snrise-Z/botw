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
    /// Sets the actor that the shop UI should talk to.
    void setClerkActor(ksys::act::Actor* actor);
    /// Clears the shop UI's clerk actor.
    void resetClerkActor();
    /// Initialises the shop UI's screens.
    void initStubbed();
    /// Applies the horse gear that the shop item list's cursor is currently on.
    void applyHorseGearSelection();
    /// Closes the shop screen of the given kind. The body (0x71009816b0) has not been decompiled
    /// yet; only its signature is known.
    void closeShopScreen(s32 kind, bool param);
};

}  // namespace uking::ui
