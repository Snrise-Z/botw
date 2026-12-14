#pragma once

#include <container/seadPtrArray.h>
#include <container/seadStrTreeMap.h>
#include <gfx/seadViewport.h>
#include <heap/seadHeap.h>
#include <math/seadBoundBox.h>
#include <prim/seadSafeString.h>

#include "Game/Scene/StageSelectData.h"
#include "KingSystem/Framework/frmDebugMenuSkin.h"
#include "KingSystem/Framework/frmStageSelectMenu.h"
#include "KingSystem/Framework/frmStateMachine.h"
#include "KingSystem/Graphics/FixedDrawMethodList.h"
#include "KingSystem/Graphics/aglRenderer.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadDebugMenu.h"
#include "KingSystem/Utils/seadDebugMenuPage.h"

namespace sead {
class Heap;
}

namespace ksys {
class Revision;
}

namespace uking {

/// Adds a page to the debug menu that shows the map type flags of the current stage. The
/// arguments are the map type, the map name and the pack name.
void genStageUpdateMapTypeFlags(const sead::SafeString& map_type, const sead::SafeString& map_name,
                                const sead::SafeString& pack_name);

/// Adds the debug menu page that shows the stage-select entries of `data`, or returns the page
/// that is already registered for `index`.
sead::DebugMenuPage<sead::DebugMenuItem>* addDebugMenuPage(sead::DebugMenu* menu, s32 index,
                                                           s32 num_entries,
                                                           const sead::SafeString& name,
                                                           sead::Heap* heap);

/// The layout bounds of the stage-select screen. Not decompiled yet.
extern sead::BoundBox2f sScreenBounds;

/// The debug menu that lists the stage-select entries.
class StageSelect {
public:
    struct InitArg {
        sead::SafeString name;  // 0x00
        sead::Heap* heap;       // 0x10
    };

    /// Binds a member function of the stage-select screen so that it can be used as the callback
    /// of a draw method.
    using DrawMethodFunction = sead::Delegate1<StageSelect, s32>;

    StageSelect();

    /// Sets up the debug menu with the entries of `arg.name`.
    bool init(const InitArg& arg);

    /// Adds the entries of `data` to `page` and to the debug menu.
    void addPagesRecursively(s32* index, sead::DebugMenuPageBase* page, StageSelectData* data,
                             sead::Heap* heap, const sead::SafeString& name);

    /// Draws the stage-select menu in `context`.
    void drawObj(s32 context);

private:
    u8 _8 = 0;                        // 0x008
    sead::SafeString _10;             // 0x010
    void* _20 = nullptr;              // 0x020
    void* _28 = nullptr;              // 0x028
    sead::Viewport mViewport;         // 0x030
    ksys::frm::StateMachine<StageSelect>* mStateMachine = nullptr;  // 0x058
    ksys::frm::StageSelectMenu mMenu;                               // 0x060
    ksys::frm::DebugMenuSkin mSkin;                                 // 0x318
    sead::FixedPtrArray<sead::DebugMenuPageBase, 32> mPages;        // 0x330
    ksys::FixedDrawMethodList<1> mDrawMethods;                      // 0x440
    u8 _4c8[0x8];                     // 0x4c8 (agl::lyr::DrawMethod is 8 bytes larger in the original)
    sead::StrTreeMap<256, sead::DebugMenuPageBase*> mPageTree;  // 0x4d0
    sead::FixedSafeString<256> mStageName;                      // 0x4f0
    ksys::res::Handle _608;                                     // 0x608
    ksys::res::Handle _658;                                     // 0x658
    ksys::StringBoard mStringBoards[5];                         // 0x6a8
    sead::FormatFixedSafeString<32> mResourceVerInfo;           // 0x6d0
    sead::FormatFixedSafeString<32> mProgramVerInfo;            // 0x708
    sead::FormatFixedSafeString<128> mBuildInfo;                // 0x740
    sead::FormatFixedSafeString<32> mStageSelectName;           // 0x7d8
    sead::FormatFixedSafeString<32> mLanguageText;              // 0x810
    sead::FormatFixedSafeString<32> mToolFrontEnd;              // 0x848

public:
    static constexpr int o1 = __builtin_offsetof(StageSelect, mDrawMethods);
    static constexpr int o2 = __builtin_offsetof(StageSelect, mPageTree);
    static constexpr int o3 = __builtin_offsetof(StageSelect, mStringBoards);
    static constexpr int o4 = __builtin_offsetof(StageSelect, mResourceVerInfo);
    static constexpr int o5 = __builtin_offsetof(StageSelect, mStageName);
};
KSYS_CHECK_SIZE_NX150(StageSelect, 0x880);

template <int N> struct ShowSize;   // TEMPORARY
ShowSize<sizeof(StageSelect)> p0;
ShowSize<sizeof(sead::FixedSafeString<256>)> p1;
ShowSize<sizeof(sead::StrTreeMap<256, sead::DebugMenuPageBase*>)> p2;
ShowSize<sizeof(sead::FixedPtrArray<sead::DebugMenuPageBase, 32>)> p3;
ShowSize<sizeof(ksys::FixedDrawMethodList<1>)> p4;
ShowSize<sizeof(ksys::res::Handle)> p5;
ShowSize<sizeof(sead::Viewport)> p6;
ShowSize<sizeof(ksys::frm::StageSelectMenu)> p7;
ShowSize<sizeof(ksys::frm::DebugMenuSkin)> p8;
ShowSize<sizeof(sead::FormatFixedSafeString<128>)> p9;
ShowSize<sizeof(sead::FormatFixedSafeString<32>)> p10;
ShowSize<sizeof(sead::SafeString)> p11;
ShowSize<StageSelect::o1> q1;
ShowSize<StageSelect::o2> q2;
ShowSize<StageSelect::o3> q3;
ShowSize<StageSelect::o4> q4;
ShowSize<StageSelect::o5> q5;

}  // namespace uking
