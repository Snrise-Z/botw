#pragma once

#include <basis/seadTypes.h>
#include <math/seadBoundBox.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace eui {
class BoundingEx;
}

namespace uking::ui {

class ScreenEx;

/// Tracks the touch/pointer state of one pane of a screen and derives the drag state from it.
class PaneTouchChecker {
public:
    PaneTouchChecker() = default;
    virtual ~PaneTouchChecker() = default;

    ScreenEx* mScreen;                // 0x08
    eui::BoundingEx* mBounding;       // 0x10
    u32 mFlags;                       // 0x18
    bool mIsDragging;                 // 0x1c
    sead::Vector2f mDragStartPos;     // 0x20
    sead::Vector2f mTouchPos;         // 0x28
    sead::Vector2f mPrevTouchPos;     // 0x30
    sead::Vector2f mTouchPosMaybe;    // 0x38
    sead::Vector2f mPointerPos;       // 0x40
    sead::Vector2f mPointerPosMaybe;  // 0x48
    sead::Vector2f mSize;             // 0x50
    sead::Vector2f mDragPos;          // 0x58
    sead::Vector2f mDragOrigin;       // 0x60
    sead::Vector2f mDragDelta;        // 0x68
    sead::Vector2f mDragDir;          // 0x70
    sead::Vector2f mDragVelocity;     // 0x78
    u32 mDragDirection;               // 0x80
    f32 mDragDistance;                // 0x84
    f32 mDragThreshold;               // 0x88
    f32 mDragDecel;                   // 0x8c
    bool mDragging;                   // 0x90
    bool mDragLatched;                // 0x91

    sead::BoundBox2f mBounds;  // 0x94

    bool mTouchActive;               // 0xa4
    bool mWasTouchActive;            // 0xa5
    bool mDebugDrawEnabled;          // 0xa6
    u32 mDebugCounter;               // 0xa8
    sead::Vector2f mDebugPointSize;  // 0xac
};
KSYS_CHECK_SIZE_NX150(PaneTouchChecker, 0xb8);

/// Owns the pane touch checkers of a screen.
class PaneTouchCheckerTable {
public:
    PaneTouchCheckerTable();
    virtual ~PaneTouchCheckerTable();

    PaneTouchChecker* getChecker(s32 index) const;

private:
    sead::Heap* mHeap;             // 0x08
    ScreenEx* mScreen;             // 0x10
    const void* mPaneData;         // 0x18
    s32 mNumCheckers;              // 0x20
    PaneTouchChecker** mCheckers;  // 0x28
    bool mUpdateEnabled;           // 0x30
};
KSYS_CHECK_SIZE_NX150(PaneTouchCheckerTable, 0x38);

void updatePaneTouchDebugArrows(PaneTouchChecker* checker);

}  // namespace uking::ui
