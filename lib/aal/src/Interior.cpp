#include "aal/Interior.h"

#include <basis/seadNew.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>

#include "aal/Interior4point1ch.h"
#include "aal/Interior5point1ch.h"
#include "aal/InteriorSquare.h"
#include "aal/InteriorStereo.h"
#include "aal/InteriorWide.h"
#include "aal/Meter.h"
#include "aal/SpeakerBalanceUnifierMgr.h"
#include "aal/SystemAccessor.h"

namespace aal {

// NON_MATCHING: the compiler schedules the inlined base/derived constructor stores in a different
// order and allocates registers differently; the same objects are allocated, the same base classes
// are initialised and every field is set to the same value.
Interior* Interior::create(InteriorType type, sead::Heap* heap) {
    switch (type) {
    case InteriorType::Stereo:
        return new (heap) InteriorStereo();
    case InteriorType::Surround5point1ch:
        return new (heap) Interior5point1ch();
    case InteriorType::Surround4point1ch:
        return new (heap) Interior4point1ch();
    case InteriorType::Square:
        return new (heap) InteriorSquare();
    case InteriorType::Wide:
        return new (heap) InteriorWide();
    default:
        return nullptr;
    }
}

void Interior::setInteriorSize(f32 size) {
    if (size > 0.0f) {
        mInteriorSize = size;

        SpeakerBalanceUnifierMgr* mgr = SystemAccessor::getSpeakerBalanceUnifierMgr();
        if (mgr)
            mgr->setupInteriorSize();
    }
}

f32 Interior::getInteriorSizeAsInGameLength() const {
    return Meter::toLength(mInteriorSize);
}

s32 Interior::getSpeakerChannelAngleIdx(SpeakerChannel channel) const {
    switch (channel) {
    case SpeakerChannel::FrontLeft:
        return -static_cast<s32>(mFrontSpeakerAngleIdx);
    case SpeakerChannel::FrontRight:
        return static_cast<s32>(mFrontSpeakerAngleIdx);
    case SpeakerChannel::RearLeft:
        return -static_cast<s32>(mRearSpeakerAngleIdx);
    case SpeakerChannel::RearRight:
        return static_cast<s32>(mRearSpeakerAngleIdx);
    default:
        return 0;
    }
}

f32 Interior::getFrontSpeakerAngle() const {
    return sead::Mathf::idx2rad(mFrontSpeakerAngleIdx);
}

f32 Interior::getRearSpeakerAngle() const {
    return sead::Mathf::idx2rad(mRearSpeakerAngleIdx);
}

void Interior::setRearSpeakerGain(f32 gain) {
    if (gain >= 0.0f && gain <= 1.0f)
        mRearSpeakerGain = gain;
}

}  // namespace aal
