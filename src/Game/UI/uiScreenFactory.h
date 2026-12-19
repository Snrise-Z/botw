#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace eui {
class Screen;
class DrawTarget;
}  // namespace eui

namespace uking::ui {

/// Factory for UI screens. Only the parts used by eui::ScreenMgr and the root task are modelled.
class ScreenFactory {
public:
    ScreenFactory() = default;
    virtual ~ScreenFactory();

    virtual eui::Screen* create(sead::Heap* heap, s32 id);
    virtual const char* getName(s32 id);
    virtual s32 getCount();
    /// @return whether the given render type is drawn to the DRC (gamepad) target.
    virtual eui::DrawTarget getDrawTarget(u8 render_type);
};

}  // namespace uking::ui
