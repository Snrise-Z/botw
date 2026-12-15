#include "Game/UI/uiTouchTapGesture.h"

namespace uking::ui {

TouchTapGesture::TouchTapGesture()
    : mFlags(0), mCount(0), mMaxCount(2), mState(0), mMaxDistanceSquared(400.0f), mMaxDuration(240),
      mTimestamp(nn::os::GetSystemTick()) {
    mArea.setUndef();
    mFlags |= 2;
}

TouchTapGesture::~TouchTapGesture() = default;

sead::BoundBox2f& TouchTapGesture::getArea() {
    return mArea;
}

}  // namespace uking::ui
