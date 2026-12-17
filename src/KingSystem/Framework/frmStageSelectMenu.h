#pragma once

#include <gfx/seadViewport.h>
#include <math/seadVector.h>

#include <debug/seadDebugMenu.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class DebugMenuSkinBase;
class DrawContext;
class Heap;
}  // namespace sead

namespace ksys::frm {

class DebugMenuSkin;

/// The debug menu of the stage-select screen.
class StageSelectMenu {
public:
    StageSelectMenu();

    virtual ~StageSelectMenu();

    /// Initialises the menu so that it fills the screen bounds `area` of `viewport`.
    void init(const sead::Viewport* viewport, const sead::Vector2f& area,
              const sead::Vector2f& screen_area);

    /// Makes `skin` the skin that the menu is drawn with.
    void setSkin(sead::DebugMenuSkinBase* skin);

    /// Runs the state machine that drives the menu.
    void runStateMachine();

    /// Draws the menu for the display with index `display_index`.
    void drawObj(sead::DrawContext* draw_context, s32 display_index);

    sead::DebugMenu& getDebugMenu() { return mDebugMenu; }

private:
    // 0x08: not decompiled yet.
    u8 _8[0x58];

    const sead::Viewport* mViewport = nullptr;  // 0x60

    // 0x68: not decompiled yet.
    u8 _68[0x30];

    sead::DebugMenu mDebugMenu;  // 0x98
};
KSYS_CHECK_SIZE_NX150(StageSelectMenu, 0x2b8);

}  // namespace ksys::frm
