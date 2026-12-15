#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

#include "aal/AuxBusCtrl.h"
#include "aal/BusType.h"
#include "aal/DeviceType.h"
#include "aal/SimpleTimedFader.h"

namespace sead {
class Heap;
}  // namespace sead

namespace aal {

/// Owns the aux bus control objects and the final mix.
class AuxBusMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(AuxBusMgr)

public:
    struct InitializeArg {
        u8 mEnabled;              // 0x00
        u32 mChannelCount;        // 0x04
        u32 mSampleFormat;        // 0x08
        u32 mSampleRate;          // 0x0c
        u32 mFinalMixOutputMode;  // 0x10
        u32 mBusOutputMode[3];    // 0x14
    };

    /// Pair of environment FX send limits.
    struct EnvFxSendLimit {
        f32 mMin;  // 0x00
        f32 mMax;  // 0x04
    };

    AuxBusMgr();
    ~AuxBusMgr();

    void initialize(const InitializeArg& arg, sead::Heap* heap);
    void calc();
    AuxBusCtrl* getAuxBusCtrl(BusType bus_type, DeviceType device_type) const;
    f32 getAudioFrameTime() const;
    f32 getSampleRate() const { return mSampleRate; }
    void setEnvFxSend(f32 send, f32 return_level, f32 fade_rate);
    f32 getMinEnvFxSend() const;
    f32 getMaxEnvFxSend() const;

private:
    friend class SoundSource;

    AuxBusCtrl*** mBusCtrlTable = nullptr;  // 0x28
    AuxBusCtrl* mFinalMixCtrl = nullptr;    // 0x30
    s32 mFrameSampleCount = 160;            // 0x38
    f32 mSampleRate = 32000.0f;             // 0x3c
    BusType mEnvFxSendBus = BusType::AuxA;  // 0x40
    SimpleTimedFader mMinEnvFxSend{1.0f};   // 0x48
    SimpleTimedFader mMaxEnvFxSend{1.0f};   // 0x60
    f32 mEnvFxSend = 0.0f;                  // 0x78
    f32 mEnvFxReturn = 0.0f;                // 0x7c
    f32 _80 = 0.0f;                         // 0x80
    EnvFxSendLimit mEnvFxSendLimit;         // 0x84
};
static_assert(sizeof(AuxBusMgr) == 0x90, "aal::AuxBusMgr size mismatch");

}  // namespace aal
