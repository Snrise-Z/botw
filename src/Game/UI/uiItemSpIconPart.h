#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The small "special" icon that shows a weapon or armor bonus, shared by several pause-menu and
/// main-screen parts.
class ItemSpIconPart {
public:
    ItemSpIconPart();
    virtual ~ItemSpIconPart();

    void init(eui::LayoutEx* layout);
    void setFrame(f32 frame);
    void close();

private:
    eui::LayoutEx* mLayout = nullptr;          // 0x08
    eui::Animator* mTexPatternAnim = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(ItemSpIconPart, 0x18);

}  // namespace uking::ui
