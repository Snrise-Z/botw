#pragma once

#include <basis/seadTypes.h>
#include <limits>
#include <math/seadVector.h>

#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// One of the marker widgets the 3D main screen keeps around. The widget is what actually gets
/// placed over a marker; it is only filled in while the marker is displayed.
struct MarkerWidget {
    /// The state of a widget that was not handed a marker.
    static constexpr u32 cStateNone = 5;

    /// The parts layout of the marker widget.
    eui::LayoutEx* mLayout = nullptr;  // 0x00
    /// The animators of the parts layout's "Change", "State" and "Kasige" animations.
    /// ScreenMainScreen3D::initializeImpl (0x7100a11ee4) creates them with
    /// eui::LayoutEx::tryCreateAnimatorAuto() and stores them at widget+0x08, +0x10 and +0x18.
    eui::Animator* mChangeAnimator = nullptr;  // 0x08
    eui::Animator* mStateAnimator = nullptr;   // 0x10
    eui::Animator* mKasigeAnimator = nullptr;  // 0x18
    sead::Vector3f mPos;                       // 0x20
    /// The distance of the marker along the camera's view direction.
    f32 mDistance = std::numeric_limits<f32>::max();  // 0x2c
    /// The frame the "State" animation is stopped at, as a fraction of its frame size.
    f32 mFrameRatio = 0;  // 0x30
    /// The state the widget is in: the MainScreen3DMarker::mType of the marker it was last handed,
    /// or cStateNone if it was not handed one.
    u32 mState = cStateNone;  // 0x34
    /// The state the widget was in before the current one.
    u32 mPrevState = cStateNone;  // 0x38
    /// The id of the marker the widget displays, or -1 if it displays none.
    s32 mMarkerId = -1;  // 0x3c
};
KSYS_CHECK_SIZE_NX150(MarkerWidget, 0x40);

}  // namespace uking::ui
