#include "Game/UI/uiTouchFlickGesture.h"

#include <controller/seadControllerBase.h>

namespace uking::ui {

TouchFlickGesture::TouchFlickGesture()
    : mFlags(0), mHistoryFrames(30), mState(0), mMinDistance(3.0f), mMaxDistance(20.0f),
      mDistance(0.0f), mMaxDuration(160), mStartPos(sead::ControllerBase::cInvalidPointer),
      mDirection(sead::ControllerBase::cInvalidPointer), mTimestamp(nn::os::GetSystemTick()) {
    mArea.setUndef();
}

TouchFlickGesture::~TouchFlickGesture() = default;

sead::BoundBox2f& TouchFlickGesture::getArea() {
    return mArea;
}

u8 TouchFlickGesture::getHistoryFrames() const {
    return mHistoryFrames;
}

}  // namespace uking::ui
