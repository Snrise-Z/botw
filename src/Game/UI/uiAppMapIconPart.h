#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiPartBase.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace uking::ui {

class MapAppDataMgr;
class MapIconPartEntry;

/// The part of the map app that manages the icons displayed on the map.
class AppMapIconPart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

    explicit AppMapIconPart(eui::LayoutEx* owner);
    ~AppMapIconPart() override;

    /// Sets up the icon widgets and looks up the layouts used by the part.
    void init();

    /// Updates the icons of the part.
    void update();

    /// @return the map app's current zoom level.
    s32 getZoomLevel() const { return mZoomLevel; }

private:
    /// The number of icon types that have a widget.
    static constexpr s32 cNumIconTypes = 33;

    /// Creates the widget lists for all icon types.
    void createIconEntries(sead::Heap* heap);

    /// Creates @a num widgets of type @a T and adds them to one of the widget lists.
    /// @a paneName is the name of the pane to use, or an empty string to derive it from @a name.
    template <typename T>
    void createParts(sead::Heap* heap, const sead::SafeStringBase<char>& name, s32 num,
                     const sead::SafeStringBase<char>& paneName);

    /// The widgets of each icon type.  // 0x130
    sead::PtrArray<MapIconPartEntry> mIconEntries[cNumIconTypes];

    u8 _340[0x344 - 0x340];
    /// The map app's current zoom level, used to look up the per-zoom icon visibility table.
    s32 mZoomLevel;  // 0x344
    s32 _348;        // 0x348
    bool _34c;       // 0x34c
    u8 _34d[3];      // 0x34d
    s32 _350;        // 0x350
    s32 _354;        // 0x354
    f32 _358;        // 0x358
    u8 _35c[0x378 - 0x35c];

    /// The layout of the button that is displayed on the selected icon.
    eui::LayoutEx* mIconBtnLayout;  // 0x378

    eui::Animator* mSelectAnimator;         // 0x380
    eui::Animator* mDecideAnimator;         // 0x388
    eui::Animator* mTexPatternAnimator;     // 0x390
    eui::Animator* mColorAnimator;          // 0x398
    eui::Animator* mLoopSAnimator;          // 0x3a0
    eui::Animator* mSpAnimator;             // 0x3a8
    eui::Animator* mGuardianLoopAnimator;   // 0x3b0
    eui::Animator* mGuardianStateAnimator;  // 0x3b8
    eui::Animator* mHorseLoopAnimator;      // 0x3c0
    eui::Animator* mHorseStateAnimator;     // 0x3c8
    eui::Animator* mYunboLoopAnimator;      // 0x3d0
    eui::Animator* mYunboStateAnimator;     // 0x3d8
    eui::Animator* mWolfLinkLoopAnimator;   // 0x3e0
    eui::Animator* mWolfLinkStateAnimator;  // 0x3e8

    /// The layout of the button that is displayed while the select button is held.
    eui::LayoutEx* mIconBtnDecideLayout;      // 0x3f0
    eui::Animator* mBtnDecideSelectAnimator;  // 0x3f8
    eui::Animator* mBtnDecideDecideAnimator;  // 0x400

    u8 _408[0x410 - 0x408];

    /// The icon the cursor is currently on.
    MapIconPartEntry* mHoveredIcon;  // 0x410

    u8 _418[0x420 - 0x418];

    /// The map app's icon data manager.
    MapAppDataMgr* mAppDataMgr;  // 0x420

    ksys::StringBoard mStringBoards[5];  // 0x428
};
KSYS_CHECK_SIZE_NX150(AppMapIconPart, 0x450);

/// The map app's icon part that is currently active, or null if the map app is not open.
extern AppMapIconPart* sAppMapIconPart __attribute__((visibility("hidden")));

}  // namespace uking::ui
