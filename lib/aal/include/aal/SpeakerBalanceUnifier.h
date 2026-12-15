#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <prim/seadSafeString.h>
#include <thread/seadCriticalSection.h>

#include "KingSystem/Utils/Types.h"

#include "aal/AssetInfo.h"
#include "aal/DeviceType.h"
#include "aal/FixedNamedObj.h"
#include "aal/Handle.h"
#include "aal/ISpeakerBalanceSupplier.h"
#include "aal/SimpleTimedFader.h"
#include "aal/SoundSource.h"
#include "aal/SpeakerBalanceUnifierArea.h"
#include "aal/SpeakerChannelVolume.h"
#include "aal/StartResult.h"

namespace sead {
class Heap;
}

namespace aal {

class Attenuator;
class Emitter;
class IUnifiable;
class Listener;
class SpeakerBalanceUnifierMgr;

/// Combines the speaker balances of the sound sources and unifiables registered on a listener
/// into a single balance. The balance unifiers are pooled and owned by SpeakerBalanceUnifierMgr.
class SpeakerBalanceUnifier : public ISpeakerBalanceSupplier, public FixedNamedObj<32> {
    SEAD_RTTI_OVERRIDE(SpeakerBalanceUnifier, ISpeakerBalanceSupplier)

public:
    /// The per-listener speaker balance being faded towards its target.
    class ListenerSpeakerBalance {
    public:
        ListenerSpeakerBalance();

        void setSpeakerBalance(DeviceType device, const SpeakerChannelVolume& volume, f32 step);

        /* 0x00 */ f32 mVolume[DeviceType::size()][6];
        /* 0x18 */ SimpleTimedFader mFaders[DeviceType::size()][6];
    };
    KSYS_CHECK_SIZE_NX150(ListenerSpeakerBalance, 0xa8);

    SpeakerBalanceUnifier();
    ~SpeakerBalanceUnifier() override;

    void initialize(s32 areaNum, sead::Heap* heap);
    void finalize();
    void clearUnifiable();
    void calc();
    void updateFaders_();

    void addUnifiable(IUnifiable* unifiable);
    void removeUnifiable(IUnifiable* unifiable);

    void setRegisterCullingDistance(f32 distance);

    Handle emit(const AssetInfo& assetInfo, SoundSource::SetupInfo* setupInfo, StartResult* result);
    void initializeExtSounds(s32 num, sead::Heap* heap);
    bool addExtSoundSource(SoundSource* source);
    bool isExtSoundSourceAddable(SoundSource* source) const;

    void setAttenuator(Attenuator* attenuator);
    void setInteriorNum(s32 num);
    void setSpread(f32 spread);
    void setListenerDirectivityEnabled(bool enabled);
    void setSpeakerBalanceMoveStep(f32 step);
    void setEnvFxMoveStep(f32 step);
    void setDistFilterMoveStep(f32 step);

    void calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device, s32 numChannels,
                            s32 channelIndex, f32 volume) override;
    void calcSpeakerBalance(SpeakerChannelVolume* out, DeviceType device, s32 channelIndex,
                            f32 volume) override;
    f32 getEnvFxReduction() const override;
    f32 getFilterReduction() const override;
    f32 getPriorityReduction() const override;
    f32 getLpf() const override;
    f32 getReductionVolumeMax(s32 channel) const override;

    void execOnAllocated(const sead::SafeStringBase<char>& name, sead::Heap* heap);
    void execOnFree();
    void initParams_();

private:
    friend class SpeakerBalanceUnifierMgr;
    friend class SoundSourceUnifierTarget;

    // ListImpl's node-based mutators are protected, so expose the few operations we need.
    class List : public sead::ListImpl {
    public:
        void pushBack(sead::ListNode* node) { ListImpl::pushBack(node); }
        void erase(sead::ListNode* node) { ListImpl::erase(node); }
        sead::ListNode* front() const { return mStartEnd.next(); }
        sead::ListNode* endNode() const { return const_cast<sead::ListNode*>(&mStartEnd); }
    };

    static IUnifiable* toUnifiable(sead::ListNode* node);

    /* 0x058 */ sead::ListNode mListNode;
    /* 0x068 */ bool mInitialized;
    /* 0x069 */ bool mIsAllocated;
    /* 0x070 */ sead::Buffer<SpeakerBalanceUnifierArea> mAreas;
    /* 0x080 */ List mUnifiableList;
    /* 0x098 */ bool mUnifiableEmpty;
    /* 0x0a0 */ Emitter* mEmitter;
    /* 0x0a8 */ sead::Buffer<Handle> mExtSoundHandles;
    /* 0x0b8 */ sead::Buffer<ListenerSpeakerBalance> mListenerSpeakerBalances;
    /* 0x0c8 */ f32 mEnvFxReduction;
    /* 0x0cc */ f32 mFilterReduction;
    /* 0x0d0 */ f32 mPriorityReduction;
    /* 0x0d4 */ f32 mLpf;
    /* 0x0d8 */ f32 mFilterReductionExtra;
    /* 0x0dc */ u32 _dc;
    /* 0x0e0 */ SimpleTimedFader mEnvFxFader;
    /* 0x0f8 */ SimpleTimedFader mDistFilterFader;
    /* 0x110 */ Attenuator* mAttenuator;
    /* 0x118 */ u16 mAreaActiveFlags;
    /* 0x11a */ u16 _11a;
    /* 0x11c */ s32 mInteriorNum;
    /* 0x120 */ f32 mSpeakerBalanceMoveStep;
    /* 0x124 */ f32 mEnvFxMoveStep;
    /* 0x128 */ f32 mDistFilterMoveStep;
    /* 0x12c */ u32 _12c;
    /* 0x130 */ SpeakerChannelVolume mUnifierVolume;
    /* 0x148 */ bool mActive;
    /* 0x149 */ bool mUseUnifierVolume;
    /* 0x14a */ u8 _14a[6];
    /* 0x150 */ sead::CriticalSection mCriticalSection;
    /* 0x190 */ f32* mReductionVolumeMax;
};
KSYS_CHECK_SIZE_NX150(SpeakerBalanceUnifier, 0x198);

}  // namespace aal
