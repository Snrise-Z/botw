#include "Game/UI/uiItemIconSmokeElectPairMaybe.h"

#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

ItemIconSmokeElectPairMaybe::ItemIconSmokeElectPairMaybe() {}

ItemIconSmokeElectPairMaybe::~ItemIconSmokeElectPairMaybe() {}

// NON_MATCHING: the compiler tests index 0 before index 1 and inverts the null test as a result,
// which changes the branch layout but not the returned layout.
eui::LayoutEx* ItemIconSmokeElectPairMaybe::getLayout(s32 index) {
    if (index == 1)
        return mElectLayout;
    if (index == 0)
        return mSmokeLayout;
    return nullptr;
}

// NON_MATCHING: the compiler tests index 0 before index 1 and inverts the null test as a result,
// which changes the branch layout but not the layout that is closed.
void ItemIconSmokeElectPairMaybe::closeByIndex(s32 index, bool onlyIfOpening) {
    eui::LayoutEx* layout;
    if (index == 1)
        layout = mElectLayout;
    else if (index == 0)
        layout = mSmokeLayout;
    else
        return;

    if (!layout)
        return;

    const u8 state = static_cast<u8>(layout->mAnimState);
    if (onlyIfOpening) {
        if (static_cast<u32>(state - 1) <= 1)
            layout->startAnimCloseImpl_(false, false);
    } else if (state != 0) {
        layout->startAnimCloseImpl_(false, true);
    }
}

// NON_MATCHING: the compiler tests index 0 before index 1 and inverts the null test as a result,
// which changes the branch layout but not the result.
bool ItemIconSmokeElectPairMaybe::isOpenMaybe(s32 index) const {
    eui::LayoutEx* layout;
    if (index == 1)
        layout = mElectLayout;
    else if (index == 0)
        layout = mSmokeLayout;
    else
        return false;

    if (!layout)
        return false;

    return static_cast<u32>(static_cast<u8>(layout->mAnimState) - 1) <= 1;
}

// NON_MATCHING: the compiler tests index 0 before index 1 and inverts the null test as a result,
// which changes the branch layout but not the pane that is reparented.
void ItemIconSmokeElectPairMaybe::reparentLayoutRootPane(s32 index, nn::ui2d::Pane* pane) {
    eui::LayoutEx* layout;
    if (index == 1)
        layout = mElectLayout;
    else if (index == 0)
        layout = mSmokeLayout;
    else
        return;

    if (!layout)
        return;

    nn::ui2d::Pane* root = layout->GetPane();
    nn::ui2d::Pane* parent = root->GetParent();
    if (parent)
        parent->RemoveChild(root);

    pane->AppendChild(layout->GetPane());
}

// The two layouts are independent, so each is closed only when it is not already closed.
void ItemIconSmokeElectPairMaybe::closeBoth() {
    if (mSmokeLayout && mSmokeLayout->mAnimState != 0)
        mSmokeLayout->startAnimCloseImpl_(false, true);

    if (mElectLayout && mElectLayout->mAnimState != 0)
        mElectLayout->startAnimCloseImpl_(false, true);
}

}  // namespace uking::ui
