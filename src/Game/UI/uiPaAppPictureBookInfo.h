#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiPictureLoader.h"
#include "Game/UI/uiSlideObjectContent.h"
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Material;
class Pane;
class TextureInfo;
}  // namespace nn::ui2d

namespace sead {
class Heap;
}

namespace eui {
class Animator;
class LayoutEx;
class TraceGaugeControl;
}  // namespace eui

namespace ksys::res {
class Handle;
}  // namespace ksys::res

namespace uking::ui {

// Shared data of the AppPictureBook screen's translation unit. These are filled in by
// ScreenAppPictureBook and consumed here.
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sPictureBookMessageSet;
/// The resource requester name used when loading the entry picture for the screen.
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sPictureBookRequester;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sNameWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sPhotoInfoWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTextAWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTextBWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTextCWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTextDWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTextEWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTextFWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sParamWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTitleAWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sSubTitleFWidget;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sWeaponShieldType;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sWeaponBowType;
KSYS_VISIBILITY_HIDDEN extern sead::SafeString sBulletType;

KSYS_VISIBILITY_HIDDEN extern nn::ui2d::TextureInfo sDefaultTextureInfo;
KSYS_VISIBILITY_HIDDEN extern sead::PtrArray<PictureLoader> sPictureLoaders;

/// The number of entries in the picture book; entries are indexed by the actor name array.
KSYS_VISIBILITY_HIDDEN extern s32 sNumEntries;
/// The entry index from which setPictureBookEntrySubText uses its second display mode.
KSYS_VISIBILITY_HIDDEN extern s32 sSubTextModeBoundary;
/// Maps a picture book category index to the index of its actor name in sEntryNames.
KSYS_VISIBILITY_HIDDEN extern s32 sEntryActorIndexByCategory[500];
/// The actor names of the registered picture book entries.
KSYS_VISIBILITY_HIDDEN extern sead::FixedSafeString<64> sEntryNames[500];

/// The info page of one picture book entry. It shows the entry's name, description, drops and,
/// for weapons and food, their stats.
class PaAppPictureBookInfo : public SlideObjectContent {
    SEAD_RTTI_OVERRIDE(PaAppPictureBookInfo, SlideObjectContent)
public:
    ~PaAppPictureBookInfo() override;

    void init(sead::Heap* heap) override;
    void finalize() override;
    void update() override;
    void refresh() override;
    void releaseContent() override;

    void onEnterView() override;
    void onLeaveView() override;
    void onButtonOnStart() override;

    /// Selects the sub-text and sub-title messages for the given entry display mode.
    void setPictureBookEntrySubText(s32 mode);

    /// Displays the attack or guard power of the weapon with the given actor name.
    void setWeaponPowerInfo(const char* actor_name);

    /// Displays the health recovery and cooking effect of the food with the given actor name.
    void setPictureBookItemRecoverInfo(const char* actor_name);

    /// Clears the drop list and resets the drop item widgets.
    void clearDropsInfo();

    // Not decompiled yet; only the signatures are known.
    void setDropsInfo(const char* actor_name);
    void setPictureBookDescription(const char* actor_name);
    void setPictureBookLiveSpots(const char* actor_name);
    void loadEntryPicture(const char* actor_name);

private:
    PictureLoader mPictureLoader;  // 0x48

    eui::Animator* mSensorAnim = nullptr;             // 0x330
    eui::Animator* mTypeAnim = nullptr;               // 0x338
    eui::Animator* mParam1Anim = nullptr;             // 0x340
    eui::LayoutEx* mParam1Layout = nullptr;           // 0x348
    eui::Animator* mParam0Anim = nullptr;             // 0x350
    eui::LayoutEx* mParam0Layout = nullptr;           // 0x358
    eui::TraceGaugeControl* mRecoverGauge = nullptr;  // 0x360
    eui::LayoutEx* mRecoverLayout = nullptr;          // 0x368
    nn::ui2d::Pane* mAlignPane = nullptr;             // 0x370

    nn::ui2d::Material* mItemMaterials[15]{};  // 0x378
    eui::LayoutEx* mItemLayouts[15]{};         // 0x3f0
    bool mItemRegistered[15]{};                // 0x468
    ksys::res::Handle* mItemHandles[15]{};     // 0x478
};
KSYS_CHECK_SIZE_NX150(PaAppPictureBookInfo, 0x4f0);

}  // namespace uking::ui
