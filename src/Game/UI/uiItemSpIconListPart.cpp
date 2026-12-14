#include "Game/UI/uiItemSpIconListPart.h"

#include <basis/seadNew.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiItemSpIconPart.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

ItemSpIconListPart::ItemSpIconListPart() {}

ItemSpIconListPart::~ItemSpIconListPart() {
    mIcons.freeBuffer();
}

void ItemSpIconListPart::init(eui::LayoutEx* layout, sead::Heap* heap) {
    if (!layout || !heap)
        return;

    mLayout = layout;
    mGaugeAnim = mLayout->createAnimatorAuto("Gauge", false);
    mTypeAnim = mLayout->createAnimatorAuto("Type", false);

    mIcons.tryAllocBuffer(3, heap, 8);

    sead::FixedSafeString<32> name;
    for (s32 i = 0; i < 3; ++i) {
        name.format("Pa_SpIcon_%02d", i);
        mIcons[i].init(mLayout->findPartsLayout(name.cstr()));
    }
}

}  // namespace uking::ui
