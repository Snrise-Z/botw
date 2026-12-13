#pragma once

#include "aal/Interior.h"

namespace aal {

/// A square interior layout.
class InteriorSquare : public Interior {
public:
    InteriorSquare() {
        mObjName = "インテリア（スクエア）";
        mFrontSpeakerAngleIdx = 0x60000000;
        mRearSpeakerAngleIdx = 0x60002000;
        mSpeakerAngleIdx[0] = 0;
        mSpeakerAngleIdx[1] = 0x40000000;
        mSpeakerAngleIdx[2] = 0xc0000000;
        mSpeakerAngleIdx[3] = 0xc0008000;
        mSpeakerAngleIdx[4] = 0xe0000000;
    }

    bool hasCenter() const override { return false; }
    bool hasLFE() const override { return false; }
    bool hasRear() const override { return true; }
};

}  // namespace aal
