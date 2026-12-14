#include "Game/UI/uiPaneSlideGroupMaybe.h"

#include <math/seadMathCalcCommon.h>

#include "Game/UI/uiUtils.h"

namespace uking::ui {

// Tuning values shared by the slide and settle springs. Their order matches how the original
// binary lays them out in memory.
static const f32 sSpringParams[] = {
    15.0f,  // initial settle speed
    0.6f,   // spring speed decay rate
    0.35f,  // spring damping
    50.0f,  // maximum velocity
    100.0f  // settle range
};

static const sead::Color4f cRectDebugColor(0.0f, 0.0f, 1.0f, 1.0f);
static const sead::Color4f cPointDebugColor(1.0f, 1.0f, 1.0f, 1.0f);

PaneSlideGroupMaybe::PaneSlideGroupMaybe()
    : mScreen(nullptr), mAnchor(sead::Vector2f::zero), mSpan(0.0f), mSlide(0.0f),
      mSlideTarget(0.0f), mDir(1), mPaneSpacing(50.0f), mRect(0.0f, 0.0f, 0.0f, 0.0f), mPaneNum(0),
      mSlideGain(0.28f), mSlideMaxStep(300.0f), mSlideDeadzone(0.1f), mSpring(sead::Vector2f::zero),
      mSpringSpeed(0.0f), mSpringDir(3), mSpringStepFunc(nullptr), mDebugDraw(false) {}

PaneSlideGroupMaybe::~PaneSlideGroupMaybe() {
    mPanes.freeBuffer();
}

// NON_MATCHING: register allocation and instruction scheduling differ; the zero-vector
// initialization is sunk into the default path and float moves go through general registers.
void PaneSlideGroupMaybe::initPaneSlideGroup(sead::Heap* heap, eui::Screen* screen,
                                             const InitArg& arg, const SpringArg& spring) {
    mDir = arg.dir;
    mPaneSpacing = arg.paneSpacing;
    mRect.x = arg.start.x;
    mRect.y = arg.start.y;
    mRect.z = arg.end.x;
    mRect.w = arg.end.y;
    mPaneNum = arg.paneNum;

    mSlideGain = spring.gain;
    mSlideMaxStep = spring.maxStep;
    mSlideDeadzone = spring.deadzone;

    if (mPaneNum >= 1) {
        mScreen = screen;
        mPanes.allocBuffer(mPaneNum, heap, 8);

        sead::Vector2f anchor = sead::Vector2f::zero;
        const f32 mid_x = (mRect.x + mRect.z) * 0.5f;
        const f32 mid_y = (mRect.y + mRect.w) * 0.5f;
        switch (mDir) {
        case 0:
            anchor.set(mid_x, mRect.y);
            break;
        case 1:
            anchor.set(mid_x, mRect.w);
            break;
        case 2:
            anchor.set(mRect.z, mid_y);
            break;
        case 3:
            anchor.set(mRect.x, mid_y);
            break;
        default:
            break;
        }
        mAnchor = anchor;
    }
}

// NON_MATCHING: register allocation and instruction scheduling differ; the compiled logic is
// identical.
void PaneSlideGroupMaybe::updatePaneSlideGroup(f32 dt) {
    if (mSpringStepFunc) {
        if ((this->*mSpringStepFunc)(dt)) {
            mSpring.set(0.0f, 0.0f);
            mSpringStepFunc = nullptr;
        }
    }

    // When the slide is already within the deadzone it snaps to the target.
    f32 slide = mSlideTarget;
    const f32 diff = mSlide - mSlideTarget;
    if (diff > mSlideDeadzone || diff < -mSlideDeadzone) {
        const f32 d = mSlideTarget - mSlide;
        const f32 abs_d = sead::Mathf::abs(d);
        if (abs_d > mSlideDeadzone) {
            const f32 gain_dt = mSlideGain * dt;
            const f32 max_step = mSlideMaxStep * dt;
            const f32 magnitude = abs_d * gain_dt;
            f32 step;
            if (magnitude > max_step)
                step = d < 0.0f ? -max_step : max_step;
            else if (magnitude >= mSlideDeadzone)
                step = d * gain_dt;
            else
                step = d < 0.0f ? -mSlideDeadzone : mSlideDeadzone;

            slide = mSlide + step;
        }
    }
    mSlide = slide;

    for (PaneSlideItemMaybe& pane : mPanes) {
        sead::Vector2f offset;
        if (mDir == 2 || mDir == 3)
            offset.set(mSlide, 0.0f);
        else
            offset.set(0.0f, mSlide);

        sead::Vector2f pos(mSpring.x + mAnchor.x, mSpring.y + mAnchor.y);
        pane.setPaneTranslateWithOffset(pos, offset);
    }

    if (mDebugDraw && mScreen) {
        drawDebugRectLines(mRect, mScreen, cRectDebugColor, false, false, false);
        for (PaneSlideItemMaybe& pane : mPanes) {
            drawDebugPointCoords(pane.mTranslate, mScreen, cPointDebugColor, false, false,
                                 sead::Vector2f(5.0f, 5.0f), 3.0f, 1.5f);
        }
    }
}

bool PaneSlideGroupMaybe::isPaneSlideGroupSettled(f32 threshold) const {
    const f32 diff = mSlide - mSlideTarget;
    return diff >= -threshold && diff <= threshold;
}

// NON_MATCHING: register allocation and basic-block ordering differ; the compiled logic is
// identical.
void PaneSlideGroupMaybe::paneSlideGroupStartSettle() {
    const f32 value = sead::Mathf::abs(mSlide);
    const f32 span = value - mSpan;
    const bool in_range = value <= sSpringParams[4] && value >= -sSpringParams[4];
    const bool span_in_range = span <= sSpringParams[4] && span >= -sSpringParams[4];

    s32 dir;
    switch (mDir) {
    case 0:
        dir = in_range ? 1 : -1;
        if (span_in_range)
            dir = 0;
        break;
    case 1:
        if (span_in_range)
            dir = 1;
        else
            dir = in_range ? 0 : -1;
        break;
    case 2:
        dir = in_range ? 3 : -1;
        if (span_in_range)
            dir = 2;
        break;
    case 3:
        dir = in_range ? 2 : -1;
        if (span_in_range)
            dir = 3;
        break;
    default:
        return;
    }

    if (dir == -1)
        return;

    mSpringDir = dir;
    mSpringStepFunc = &PaneSlideGroupMaybe::paneSlideSpringStep;
    mSpringSpeed = sSpringParams[0];
}

// NON_MATCHING: register allocation and instruction scheduling differ; the mirrored spring
// arithmetic is reformulated with equivalent operations.
bool PaneSlideGroupMaybe::paneSlideSpringStep(f32 dt) {
    f32 speed = 0.0f;
    f32* value = &mSpring.y;
    bool flip = false;
    f32 v = 0.0f;

    switch (mSpringDir) {
    case 0:
        speed = -mSpringSpeed;
        value = &mSpring.y;
        flip = true;
        v = *value;
        break;
    case 1:
        speed = mSpringSpeed;
        value = &mSpring.y;
        flip = false;
        v = *value;
        break;
    case 2:
        speed = mSpringSpeed;
        value = &mSpring.x;
        flip = false;
        v = *value;
        break;
    case 3:
        speed = -mSpringSpeed;
        value = &mSpring.x;
        flip = true;
        v = *value;
        break;
    default:
        break;
    }

    const f32 damping = sSpringParams[2];
    const f32 max_velocity = sSpringParams[3];

    f32 force = speed - v * damping;
    f32 new_velocity = v + force * dt;
    if (flip)
        new_velocity = -new_velocity;

    if (new_velocity > max_velocity) {
        f32 cap = flip ? -max_velocity : max_velocity;
        force = cap - v;
    }

    *value += force;

    const f32 decay_rate = dt > 0.0f ? 1.0f / dt : 1.0f;
    f32 decay = decay_rate * sSpringParams[1];
    if (decay < 0.0f)
        decay = 0.0f;
    else if (decay > 1.0f)
        decay = 1.0f;
    mSpringSpeed *= decay;

    if (mSpring.x != 0.0f)
        return false;
    return mSpring.y == 0.0f;
}

// NON_MATCHING: register allocation and instruction scheduling differ; the zero-vector
// initialization is sunk into the default path and float moves go through general registers.
void PaneSlideGroupMaybe::addPane(PaneSlideItemMaybe* pane) {
    if (!pane)
        return;

    f32 span;
    if (mPanes.size() == 0) {
        span = mSpan;
    } else {
        span = mPaneSpacing + mSpan;
        mSpan = span;
    }

    sead::Vector2f offset = sead::Vector2f::zero;
    switch (mDir) {
    case 0:
        offset.set(0.0f, span);
        break;
    case 1:
        offset.set(0.0f, -span);
        break;
    case 2:
        offset.set(-span, 0.0f);
        break;
    case 3:
        offset.set(span, 0.0f);
        break;
    default:
        break;
    }

    pane->mBaseTranslate = offset;
    pane->mGroup = this;
    mPanes.pushBack(pane);
}

}  // namespace uking::ui
