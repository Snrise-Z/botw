#pragma once

#include <basis/seadTypes.h>
#include <container/seadPtrArray.h>
#include <math/seadVector.h>
#include "Game/UI/uiPaneSlideItemMaybe.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class Screen;
}

namespace uking::ui {

/// Animates a group of panes that slide into place with a spring.
class PaneSlideGroupMaybe {
public:
    /// Layout information for the pane group.
    struct InitArg {
        s32 dir;               // 0x00
        f32 paneSpacing;       // 0x04
        sead::Vector2f start;  // 0x08
        sead::Vector2f end;    // 0x10
        s32 paneNum;           // 0x18
    };

    /// Tuning parameters for the slide spring.
    struct SpringArg {
        f32 gain;      // 0x00
        f32 maxStep;   // 0x04
        f32 deadzone;  // 0x08
    };

    PaneSlideGroupMaybe();
    virtual ~PaneSlideGroupMaybe();

    void initPaneSlideGroup(sead::Heap* heap, eui::Screen* screen, const InitArg& arg,
                            const SpringArg& spring);
    void updatePaneSlideGroup(f32 dt);
    bool isPaneSlideGroupSettled(f32 threshold) const;
    void paneSlideGroupStartSettle();
    void addPane(PaneSlideItemMaybe* pane);

private:
    friend class PaneSlideItemMaybe;

    bool paneSlideSpringStep(f32 dt);

    eui::Screen* mScreen;  // 0x08

    sead::PtrArray<PaneSlideItemMaybe> mPanes;  // 0x10

    sead::Vector2f mAnchor;                             // 0x20
    f32 mSpan;                                          // 0x28
    f32 mSlide;                                         // 0x2c
    f32 mSlideTarget;                                   // 0x30
    s32 mDir;                                           // 0x34
    f32 mPaneSpacing;                                   // 0x38
    sead::Vector4f mRect;                               // 0x3c
    s32 mPaneNum;                                       // 0x4c
    f32 mSlideGain;                                     // 0x50
    f32 mSlideMaxStep;                                  // 0x54
    f32 mSlideDeadzone;                                 // 0x58
    sead::Vector2f mSpring;                             // 0x5c
    f32 mSpringSpeed;                                   // 0x64
    s32 mSpringDir;                                     // 0x68
    bool (PaneSlideGroupMaybe::*mSpringStepFunc)(f32);  // 0x70
    bool mDebugDraw;                                    // 0x80
};
KSYS_CHECK_SIZE_NX150(PaneSlideGroupMaybe, 0x88);

}  // namespace uking::ui
