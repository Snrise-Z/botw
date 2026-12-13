#pragma once

#include "aal/Interior.h"

namespace aal {

/// A stereo interior layout.
class InteriorStereo : public Interior {
public:
    InteriorStereo() {
        mObjName = "インテリア（ステレオ）";
        mFrontSpeakerAngleIdx = 0x40000000;
        mRearSpeakerAngleIdx = 0x40000000;
        mSpeakerAngleIdx[0] = 0;
        mSpeakerAngleIdx[1] = 0;
        mSpeakerAngleIdx[2] = 0x80000000;
        mSpeakerAngleIdx[3] = 0x80000000;
        mSpeakerAngleIdx[4] = 0xc0000000;
    }

    bool hasCenter() const override { return false; }
    bool hasLFE() const override { return false; }
    bool hasRear() const override { return false; }
};

}  // namespace aal
