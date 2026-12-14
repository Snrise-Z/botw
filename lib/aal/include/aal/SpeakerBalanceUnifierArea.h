#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <math/seadVectorFwd.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {

class Attenuator;
class Listener;
class SpeakerBalanceUnifierAreaSegment;
class SpeakerChannelVolume;

/// One listener's area of influence for speaker balance unification. The area holds the
/// registered unifiable positions used to derive the speaker balance.
class SpeakerBalanceUnifierArea {
public:
    SpeakerBalanceUnifierArea();
    ~SpeakerBalanceUnifierArea();

    void initialize(sead::Heap* heap);
    void reset();
    void finalize();
    void initParams();

    bool registerPosition(const sead::Vector3f& localPos, const sead::Vector3f& anglePos);
    void calcSpeakerBalance(sead::Buffer<SpeakerChannelVolume>* volume, f32* envFxReduction,
                            f32* filterReduction, f32* priorityReduction, const Listener& listener,
                            int numDevices, f32* reductionVolumeMax);

    void setAttenuator(Attenuator* attenuator);
    void calcAttenuationExceptVolume_(f32* envFxReduction, f32* filterReduction,
                                      f32* priorityReduction, f32 distance) const;
    void setRegisterCullingDistance(f32 distance);
    void setInteriorNum(int num);
    void setSpread(f32 spread);

    static constexpr s32 cNumSegments = 0x40;

private:
    friend class SpeakerBalanceUnifier;
    /* 0x000 */ SpeakerBalanceUnifierAreaSegment* mSegments[cNumSegments];
    /* 0x200 */ Attenuator* mAttenuator;
    /* 0x208 */ f32 mSquaredRegisterCullingDistance;
    /* 0x20c */ s32 mInteriorNum;
    /* 0x210 */ f32 mSpread;
    /* 0x214 */ bool mListenerDirectivityEnabled;
};
KSYS_CHECK_SIZE_NX150(SpeakerBalanceUnifierArea, 0x218);

}  // namespace aal
