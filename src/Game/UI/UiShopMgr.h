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
    /// Updates the selection and the item information displayed by the shop.
    void setSelectedShopItemIndex(s32 index);
    /// Sets @a refresh to true if the caller needs to refresh the chosen item.
    void onShopItemDecided(bool* refresh);
    /// Applies the horse gear that the shop item list's cursor is currently on.
    void applyHorseGearSelection();
    /// Closes the shop screen of the given kind and forwards the flag to
    /// uking::ui::closeShopScreensForKind().
    /// The body (0x71009816b0) has not been decompiled yet; only its signature is known, and the
    /// meaning of the flag is not derivable from it (every caller in the game passes false).
    bool closeShopScreen(s32 kind, bool);
};

}  // namespace uking::ui
