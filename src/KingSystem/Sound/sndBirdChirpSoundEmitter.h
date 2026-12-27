#pragma once

#include <math/seadVector.h>
#include "KingSystem/Sound/sndSLinkSoundEmitter.h"

namespace ksys::snd {

class BirdChirpSoundEmitter : public SLinkSoundEmitter {
    friend class BirdChirpSoundPool;

public:
    enum class Climate : s32 {
        Temperate,
        SubTropic,
        Tropical,
        Subarctic,
        Arctic,
        Ard,
        Wet,
        WetSubtropic,
    };

    ~BirdChirpSoundEmitter() override;

protected:
    void onPreEmit(xlink2::UserInstanceSLink* user) override;
    void onPostEmit(xlink2::UserInstanceSLink* user, xlink2::HandleSLink* handle) override;

private:
    s32 mPriority = 0;
    sead::Vector3f mPosition{0.0f, 0.0f, 0.0f};
    f32 mForestDensity = 0.0f;
    u32 mTimeSlot = 0;
    Climate mClimate = Climate::Temperate;
};
KSYS_CHECK_SIZE_NX150(BirdChirpSoundEmitter, 0xc0);

}  // namespace ksys::snd
