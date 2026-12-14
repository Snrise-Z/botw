#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/FixedNamedObj.h"
#include "aal/ISpeakerBalanceSupplier.h"

namespace sead {
class Heap;
}

namespace aal {

class SpeakerChannelVolume;
class SpeakerBalanceUnifierMgr;

/// Computes and applies the speaker balance of a single unified sound. The balance unifiers are
/// pooled and owned by SpeakerBalanceUnifierMgr.
///
/// Only the members and bases used by SpeakerBalanceUnifierMgr are modelled so far; the remaining
/// members are still unnamed placeholders that its own task will fill in.
class SpeakerBalanceUnifier : public ISpeakerBalanceSupplier, public FixedNamedObj<32> {
public:
    SpeakerBalanceUnifier();
    virtual ~SpeakerBalanceUnifier();

    void initialize(s32 listenerNumMax, sead::Heap* heap);
    void finalize();
    void calc();
    void setRegisterCullingDistance(f32 distance);
    void execOnAllocated(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    void execOnFree();

    void calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device, int channelIndex,
                            f32 volume) override;

private:
    friend class SpeakerBalanceUnifierMgr;

    /* 0x58 */ sead::ListNode mListNode;
    /* 0x68 */ bool mInitialized;
    /* 0x69 */ bool mIsAllocated;
    /* 0x6a */ u8 _6a[0xe6];
    /* 0x150 */ sead::CriticalSection mCriticalSection;
    /* 0x190 */ u64 _190;
};
KSYS_CHECK_SIZE_NX150(SpeakerBalanceUnifier, 0x198);

}  // namespace aal
