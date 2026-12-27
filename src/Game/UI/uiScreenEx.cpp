#include "Game/UI/uiScreenEx.h"

#include "Game/UI/uiTouchController.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiPartsEx.h"
#include "nn/ui2d/ui2d_DynamicCast.h"

namespace uking::ui {

nn::ui2d::Pane* findPartsPaneByPath(eui::LayoutEx* layout, const sead::SafeString& path,
                                    nn::ui2d::Pane** out);
nn::ui2d::Pane* findPaneByPath(eui::LayoutEx* layout, const sead::SafeString& path,
                               nn::ui2d::Parts** out);
const sead::Vector2f& getTouchPosIfTouching(const TouchController* controller);
const sead::Vector2f& getTouchPos(const TouchController* controller);

eui::AnimButton* ScreenEx::findButtonByPartsPath(const sead::SafeString& path) {
    nn::ui2d::Pane* parent = nullptr;
    auto* pane = findPartsPaneByPath(path, &parent);
    if (!pane)
        return nullptr;

    if (parent)
        return mButtonGroup->FindButtonByNameWithParentParts(pane->GetName(), parent->GetName());
    return mButtonGroup->FindButtonByName(pane->GetName());
}

nn::ui2d::Pane* ScreenEx::findPartsPaneByPath(const sead::SafeString& path, nn::ui2d::Pane** out) {
    return ui::findPartsPaneByPath(mLayout, path, out);
}

eui::AnimButton* ScreenEx::findButtonByLayout(eui::LayoutEx* layout) {
    if (!layout)
        return nullptr;
    return mButtonGroup->FindButtonByLayout(layout);
}

eui::AnimButton* ScreenEx::findNextButtonAfterPane(nn::ui2d::Pane* pane, nn::ui2d::Pane* start,
                                                   bool* reached_start) {
    if (start == pane)
        *reached_start = true;

    if (*reached_start) {
        if (auto* parts = nn::ui2d::DynamicCast<eui::PartsEx*>(pane)) {
            if (auto* button = findButtonByLayout(parts->mLayout))
                return button;
        }
    }

    for (auto& child : pane->GetChildList()) {
        if (auto* button = findNextButtonAfterPane(&child, start, reached_start))
            return button;
    }
    return nullptr;
}

s32 ScreenEx::getControlIndex(const eui::ControlBase* control) {
    s32 index = 0;
    for (const auto& entry : eui::Screen::mControlList) {
        if (&entry == control)
            return index;
        ++index;
    }
    return -1;
}

eui::ControlBase* ScreenEx::findControlByLayout(eui::LayoutEx* layout) {
    for (auto& control : eui::Screen::mControlList) {
        if (control.getLayout() == layout)
            return &control;
    }
    return nullptr;
}

nn::ui2d::Pane* ScreenEx::findPaneByPath(const sead::SafeString& path, nn::ui2d::Parts** out) {
    return ui::findPaneByPath(mLayout, path, out);
}

const sead::Vector2f& ScreenEx::getTouchPosIfTouching() {
    const auto* controller = getTouchController();
    if (!controller)
        return sead::ControllerBase::cInvalidPointer;
    return ui::getTouchPosIfTouching(controller);
}

TouchController* ScreenEx::getTouchController() {
    return sead::DynamicCast<TouchController>(getActiveControlIfAny(this));
}

const sead::Vector2f& ScreenEx::getTouchPos() {
    const auto* controller = getTouchController();
    if (!controller)
        return sead::ControllerBase::cInvalidPointer;
    return ui::getTouchPos(controller);
}

}  // namespace uking::ui
