#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Material;
}

namespace ksys::res {
class Handle;
}

namespace uking::ui {

/// The Sheikah Slate's rune icon. It tells the player whether the selected rune can be used and
/// which target it would affect.
class ItemIconPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit ItemIconPart(eui::LayoutEx* owner);
    ~ItemIconPart() override;

    void init(sead::Heap* heap);
    void update();
    void onScreenStageUnload();

private:
    eui::Animator* mChangeTypeAnim = nullptr;     // 0x130
    eui::Animator* mItemChangeAnim = nullptr;     // 0x138
    eui::Animator* mItemCancelAnim = nullptr;     // 0x140
    eui::Animator* mInvalidAnim = nullptr;        // 0x148
    s32 mAnimState = -1;                          // 0x150
    s32 mPrevAnimState = -1;                      // 0x154
    bool mIconLoadRequested = false;              // 0x158
    ksys::res::Handle* mIconHandle = nullptr;     // 0x160
    nn::ui2d::Material* mIconMaterial = nullptr;  // 0x168
    nn::ui2d::TextureInfo mIconTexture;           // 0x170
};
KSYS_CHECK_SIZE_NX150(ItemIconPart, 0x188);

}  // namespace uking::ui
