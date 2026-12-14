#include "KingSystem/ActorSystem/AS/asFrameCtrl.h"

namespace ksys::as {

FrameCtrl::FrameCtrl() {
    mFlags = 0;
    mFrame = 0.0f;
    mStartFrame = 0.0f;
    mRate = 1.0f;
    mEndFrame = 0.0f;
    mLoopStartFrame = 0.0f;
    mLoopEndFrame = 0.0f;
    mDuration = -1.0f;
}

}  // namespace ksys::as
