#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>

#include "Game/UI/uiItemSpIconPart.h"
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class Animator;
}

namespace uking::ui {

/// The large bonus icon shown on the pause menu's "new" equipment pages.
class PaPauseSpIconNewPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit PaPauseSpIconNewPart(eui::LayoutEx* owner);
    ~PaPauseSpIconNewPart() override;

    void init(sead::Heap* heap);
    void setBonus(s32 bonus);
    void stepGaugeLevelAnim(bool param);
    void clearBonusAndClose();

private:
    eui::Animator* mLevelAnim = nullptr;        // 0x130
    eui::Animator* mGaugeAnim = nullptr;        // 0x138
    sead::PtrArray<eui::Animator> mStateAnims;  // 0x140
    ItemSpIconPart mSpIcon;                     // 0x150
    s32 mBonusId = -1;                          // 0x168
    s32 mGaugeLevel = 0;                        // 0x16c
};
KSYS_CHECK_SIZE_NX150(PaPauseSpIconNewPart, 0x170);

}  // namespace uking::ui
