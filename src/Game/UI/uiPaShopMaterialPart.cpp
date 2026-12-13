#include "Game/UI/uiPaShopMaterialPart.h"
#include <nn/ui2d/ui2d_Pane.h>
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"

namespace uking::ui {

PaShopMaterialPart::PaShopMaterialPart(eui::LayoutEx* owner) : PartBase(owner) {}

PaShopMaterialPart::~PaShopMaterialPart() = default;

void PaShopMaterialPart::init() {
    mStateAnimator = mLayout->createAnimatorAuto("State", false);
}

void PaShopMaterialPart::setStateAnimFrame(u32 frame) {
    if (mStateAnimator)
        mStateAnimator->Stop(frame);
}

void PaShopMaterialPart::setNameText(const eui::MessageString& message) {
    setWidgetString_0(mLayout, "T_Name_00", message);
}

void PaShopMaterialPart::setOwnedNumText(s32 num) {
    sead::FixedSafeString<128> text;
    text.format("%d", num);
    setWidgetString(mLayout, "T_NumL_00", text);
}

void PaShopMaterialPart::setRequiredNumText(s32 num) {
    sead::FixedSafeString<128> text;
    text.format("%d", num);
    setWidgetString(mLayout, "T_NumR_00", text);
}

nn::ui2d::Material* PaShopMaterialPart::getIconPaneMaterial() const {
    nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName("P_Icon_00", true);
    if (!pane)
        return nullptr;
    return pane->GetMaterial(0);
}

}  // namespace uking::ui
