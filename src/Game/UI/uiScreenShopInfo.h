#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiStarNumWidget.h"
#include "Game/UI/uiTextureSlotArray.h"
#include "KingSystem/System/UI/uiTagProcessor.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class ControlCreator;
class LayoutEx;
class LetterAnimControl;
}  // namespace eui

namespace nn::ui2d {
class ResourceAccessor;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace uking::ui {

class PaShopItemNamePart;
class PaShopMaterialPart;
class PouchItem;
class ShopInfoSubTextPart;

/// The item info panel that the shop screens use to describe the selected item: its name, its
/// parameters (attack/defence, cooking effect, ...), its icon and, for armour, its upgrade level.
class ScreenShopInfo : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenShopInfo, ScreenEx)

public:
    ScreenShopInfo();
    ~ScreenShopInfo() override;

    void initializeImpl(sead::Heap* heap) override;
    void doBuildLayout_(const sead::SafeStringBase<char>& name,
                        nn::ui2d::ResourceAccessor* accessor) override;
    ksys::ui::TagProcessor* doCreateTagProcessor_(sead::Heap* heap) override;
    const char* getLayoutName_() const override;
    void onUpdate() override;
    void onCloseEnd() override;
    void requestOpen() override;

    /// Moves the type animation to the given layout type.
    void setLayoutType(s32 type);
    /// Stops the alpha animation at the beginning (@a reverse true) or at the end.
    void setAlphaAnim(bool reverse);
    /// Loads the icon of the item with the given name into the icon slot.
    void setItemIconByName(const sead::SafeString& name, bool reverse, s32 icon_index);
    /// Loads the icon of the given pouch item into the icon slot.
    void setItemIconFromPouchItem(PouchItem* item, bool reverse);
    /// Describes the item with the given name in the item info panel.
    void setItemInfoPanel(const sead::SafeString& name, bool equipped);
    /// Describes the given food item, including its cooking effect.
    void setPouchItemInfoPanel(PouchItem* item);
    /// Describes the next upgrade level of the given armour.
    void setArmorUpgradeInfoPanel(PouchItem* item, bool flag);

    /// Shows the sub text panels selected by @a mode, writing @a value and @a state into the
    /// panels that carry a number.
    void updatePanelsForMode(u32 mode, s32 value, s32 state);
    /// Switches the description below the item panel: 0 describes the item with the given name,
    /// 1 lists the materials required by its recipe.
    void setInfoTextMode(u32 mode, const sead::SafeString& name);
    /// Describes the materials required by the recipe of the item with the given name.
    void setRecipeMaterials(const sead::SafeString& name, bool count_equipped, s32 icon_index);
    /// Hides the porch ("have") number.
    void hidePorchNum();
    /// Sets the number shown in the porch ("have") layout.
    void setHaveNum(s32 num);

    /// Resolves a "cook effect" message tag to the name or the description of the current item's
    /// cooking effect.
    bool cookEffectMessageTagCallback(void* tag, void* message);

private:
    /// The type of a cook effect application tag. The tag is stored in a message string and carries
    /// no payload, so the tag type alone selects the text.
    enum CookEffectTagType : u16 {
        CookEffectTagType_ItemName = 7,
        CookEffectTagType_Description = 8,
    };

    eui::Animator* mTypeAnimator = nullptr;               // 0x3610
    eui::Animator* mParamAnimator = nullptr;              // 0x3618
    eui::Animator* mStateAnimator = nullptr;              // 0x3620
    eui::Animator* mAlphaAnimator = nullptr;              // 0x3628
    eui::Animator* mIconStateAnimator = nullptr;          // 0x3630
    PaShopItemNamePart* mItemInfoPart = nullptr;          // 0x3638
    ShopInfoSubTextPart* mSubTextPart1 = nullptr;         // 0x3640
    ShopInfoSubTextPart* mSubTextPart2 = nullptr;         // 0x3648
    eui::LetterAnimControl* mCaptionControl = nullptr;    // 0x3650
    sead::PtrArray<PaShopMaterialPart> mMaterialParts{};  // 0x3658
    eui::LayoutEx* mPaPorchLayout = nullptr;              // 0x3668
    eui::Animator* mPorchStateAnimator = nullptr;         // 0x3670
    StarNumWidget mStarNumWidget;                         // 0x3678
    eui::LayoutEx* mPaHaveNumLayout = nullptr;            // 0x3690
    TextureSlotArray mIconTextureSlots;                   // 0x3698
    sead::Delegate2R<ScreenShopInfo, void*, void*, bool> mCookEffectMessageCallback{
        this, &ScreenShopInfo::cookEffectMessageTagCallback};  // 0x3768
    sead::FixedSafeString<64> mCookEffectName;                 // 0x3788
    s32 mCookEffectId = -1;                                    // 0x37e0
    s32 mCookEffectLevel = 1;                                  // 0x37e4
};
KSYS_CHECK_SIZE_NX150(ScreenShopInfo, 0x37e8);

/// Looks up the shop info sub text part at the given group index and item index.
ShopInfoSubTextPart* getShopInfoSubTextPartByGroupIndex(ScreenShopInfo* screen, s32 group_index,
                                                        s32 item_index);

/// Returns the creator table that describes the controls of the shop info screen.
const void* getShopInfoPartsCreatorTable(eui::ControlCreator& creator);

}  // namespace uking::ui
