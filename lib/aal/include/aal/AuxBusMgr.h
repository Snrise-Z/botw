#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>
#include "aal/SimpleTimedFader.h"

namespace aal {

/// Manages the auxiliary buses and their FX chains.
class AuxBusMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(AuxBusMgr)

public:
    AuxBusMgr();
    ~AuxBusMgr();

    void setEnvFxSend(f32 send, f32 return_level, f32 fade_rate);

private:
    u64 _28;                             // 0x28
    u64 _30;                             // 0x30
    u32 mChannelNum;                     // 0x38
    f32 mSampleRate;                     // 0x3c
    u32 _40;                             // 0x40
    SimpleTimedFader mEnvFxSendFader;    // 0x48
    SimpleTimedFader mEnvFxReturnFader;  // 0x60
    f32 mEnvFxSend;                      // 0x78
    f32 mEnvFxReturn;                    // 0x7c
    u32 _80;                             // 0x80
    /// Default value copied from a global; the original transfers the whole 8 bytes at once and
    /// does not pad the field to 8 bytes.
    struct __attribute__((packed)) U64 {
        u64 value;
    };
    U64 mDefaultValue;  // 0x84
};
static_assert(sizeof(AuxBusMgr) == 0x90, "aal::AuxBusMgr size mismatch");

}  // namespace aal
