#pragma once

#include "aal/Interior.h"

namespace aal {

/// A 4.1 channel interior layout.
class Interior4point1ch : public Interior {
public:
    Interior4point1ch() {
        mObjName = "インテリア（4.1ch）";
        mFrontSpeakerAngleIdx = 0x15555560;
        mRearSpeakerAngleIdx = 0x4e38e380;
        mSpeakerAngleIdx[0] = 0;
        mSpeakerAngleIdx[1] = 0x38e38e20;
        mSpeakerAngleIdx[2] = 0x9c71c720;
        mSpeakerAngleIdx[3] = 0xd5555540;
        mSpeakerAngleIdx[4] = 0xeaaaaaa0;
    }

    bool hasCenter() const override { return false; }
    bool hasLFE() const override { return true; }
    bool hasRear() const override { return true; }
};

}  // namespace aal
