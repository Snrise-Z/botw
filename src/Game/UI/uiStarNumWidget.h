#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// Displays a row of stars (the upgrade level of a piece of armour).
class StarNumWidget {
public:
    StarNumWidget();
    virtual ~StarNumWidget();

    /// Sets the star widget up from the parts layout it lives in.
    void setup(eui::LayoutEx* layout);
    /// Shows the given number of stars.
    void set(s32 value);
    void close();

private:
    eui::LayoutEx* mLayout = nullptr;   // 0x08
    eui::Animator* mNumAnim = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(StarNumWidget, 0x18);

}  // namespace uking::ui
