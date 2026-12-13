#pragma once

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
class MessageString;
}  // namespace eui

namespace nn::ui2d {
class Material;
}  // namespace nn::ui2d

namespace ksys::res {
class Handle;
}  // namespace ksys::res

namespace sead {
class Heap;
}  // namespace sead

namespace uking::ui {

/// The recipe screen shown by the pause menu. It lists the ingredients of a dish and shows their
/// item icons.
class ScreenPauseMenuRecipe : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenPauseMenuRecipe, ScreenEx)

public:
    ScreenPauseMenuRecipe();
    ~ScreenPauseMenuRecipe() override;

    /// Shows the ingredient list for the given dish and opens the screen.
    void openWithRecipeIngredients(PouchItem* item);

    virtual void initializeImpl(sead::Heap* heap);
    virtual void onUpdate();
    virtual void onCloseEnd();

    bool isEnableControl() const override;

    /// @return the name of the layout ("PauseMenuRecipe_00").
    const char* getLayoutName_() const override;

private:
    static constexpr int NumIngredients = 5;

    eui::Animator* mNumAnimator = nullptr;                // 0x3610
    eui::LayoutEx* mNameLayouts[NumIngredients] = {};     // 0x3618
    eui::LayoutEx* mIconLayouts[NumIngredients] = {};     // 0x3640
    nn::ui2d::Material* mMaterials[NumIngredients] = {};  // 0x3668
    bool mIconRequested[NumIngredients] = {};             // 0x3690
    ksys::res::Handle* mIconHandles[NumIngredients];      // 0x3698
};
KSYS_CHECK_SIZE_NX150(ScreenPauseMenuRecipe, 0x36c0);

}  // namespace uking::ui
