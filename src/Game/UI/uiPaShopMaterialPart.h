#pragma once

#include <nn/font/font_Util.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
}

namespace eui {
class MessageString;
}

namespace uking::ui {

/// A shop recipe entry widget: it shows a material's name, owned and required quantities and
/// plays a state animation.
class PaShopMaterialPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit PaShopMaterialPart(eui::LayoutEx* owner);
    ~PaShopMaterialPart() override;

    void init();
    void setStateAnimFrame(u32 frame);
    void setNameText(const eui::MessageString& message);
    void setOwnedNumText(s32 num);
    void setRequiredNumText(s32 num);
    nn::ui2d::Material* getIconPaneMaterial() const;

    void setIconSlot(s32 slot) { mIconSlot = slot; }
    s32 getIconSlot() const { return mIconSlot; }

private:
    eui::Animator* mStateAnimator = nullptr;  // 0x130
    s32 mIconSlot = -1;                       // 0x138
};
KSYS_CHECK_SIZE_NX150(PaShopMaterialPart, 0x140);

}  // namespace uking::ui
