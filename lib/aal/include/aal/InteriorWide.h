#pragma once

#include "aal/Interior.h"

namespace aal {

/// A wide interior layout.
class InteriorWide : public Interior {
public:
    InteriorWide() {
        mObjName = "インテリア（ワイド）";
        mFrontSpeakerAngleIdx = 0x2aaaaac0;
        mRearSpeakerAngleIdx = 0x4e38e380;
        mSpeakerAngleIdx[0] = 0;
        mSpeakerAngleIdx[1] = 0x238e38c0;
        mSpeakerAngleIdx[2] = 0x871c71c0;
        mSpeakerAngleIdx[3] = 0xaaaaaa80;
        mSpeakerAngleIdx[4] = 0xd5555540;
    }

    bool hasCenter() const override { return false; }
    bool hasLFE() const override { return false; }
    bool hasRear() const override { return true; }
};

}  // namespace aal
