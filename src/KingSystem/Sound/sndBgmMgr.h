#pragma once

#include <aal/Handle.h>
#include <aal/ISpeakerBalanceSupplier.h>
#include <aal/SimpleTimedFader.h>
#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class DirectResource;
}  // namespace sead

namespace ksys::snd {

class BgmEntryList;
class BgmGroup;
class BgmPriorityList;
class BgmSLinkMgr;
class BgmSLinkUser;
class MusicInfoMgr;

/// Manages the BGM playback state, the per-slot BGM instances and the registered BGM links.
// FIXME: incomplete. Only the members needed to construct and initialise the manager are modelled.
class BgmMgr {
public:
    BgmMgr();
    virtual ~BgmMgr();

    void init(sead::Heap* heap, sead::Heap* heap2);

    /// Allocates the priority list and the music information table.
    virtual void initWork(sead::Heap* heap);

    /// Fades out the currently playing BGM and clears the pending start/stop requests.
    /// @a fade_type selects the fade time: 1 for the normal fade-out time, 2 for the short one
    /// and any other value for a very short fade.
    /// The body (0x7100ff8684) has not been decompiled yet; only its behaviour is known.
    void stop(s32 fade_type);

private:
    /// Per-slot BGM playback state.
    /// NOTE: the class name is inferred; it is not named in uking_functions.csv.
    class BgmInstance {
    public:
        BgmInstance();
        virtual ~BgmInstance() = default;

    private:
        u64 mHandle;     // 0x08
        u64 mHandleId;   // 0x10
        u32 mPlayId;     // 0x18
        u32 mFlags;      // 0x1c
        f32 mVolume;     // 0x20
        u32 mState;      // 0x24
        u8 mName[0x10];  // 0x28
        bool mIsActive;  // 0x38
        u8 _39[7];       // 0x39
        u64 mHandle2;    // 0x40
        u64 mHandle2Id;  // 0x48
        bool mIsUsed;    // 0x50
        u8 _51[7];       // 0x51
    };
    KSYS_CHECK_SIZE_NX150(BgmInstance, 0x58);

    /// Per-slot sound handle; supplies the speaker balance for the playing BGM.
    /// NOTE: the class name is inferred; it is not named in uking_functions.csv.
    class BgmHandle : public aal::ISpeakerBalanceSupplier {
    public:
        BgmHandle();
        ~BgmHandle() override = default;

        // 0x7100ff8e90 (no-op) and 0x7100ff8cc0.
        void calcSpeakerBalance(aal::SpeakerChannelVolume* out, aal::DeviceType device,
                                s32 channelIndex, f32 volume) override;
        void calcSpeakerBalance(aal::SpeakerChannelVolume* out, aal::DeviceType device,
                                s32 numChannels, s32 channelIndex, f32 volume) override;

    private:
        f32 mPan;             // 0x08
        s32 mMode;            // 0x0c
        aal::Handle mHandle;  // 0x10
    };
    KSYS_CHECK_SIZE_NX150(BgmHandle, 0x20);

    sead::DirectResource* mResource = nullptr;    // 0x08
    BgmPriorityList* mBgmPriorityList = nullptr;  // 0x10
    MusicInfoMgr* mMusicInfoMgr = nullptr;        // 0x18
    sead::Buffer<BgmInstance> mInstances;         // 0x20
    sead::Buffer<BgmHandle> mHandles;             // 0x30
    /// Identifier of the currently selected BgmGroup subclass; selects which group is created.
    u32 mBgmGroupType = 0;          // 0x40
    u32 _44;                        // 0x44
    BgmGroup* mBgmGroup = nullptr;  // 0x48
    /// Fade times passed to the BgmGroup and the BGM fader. 0x50 is used when starting
    /// (BgmGroup slot 0x30 = start), 0x54/0x58 when stopping (BgmGroup slot 0x38 = stop).
    f32 mFadeInTime = 2.0f;        // 0x50
    f32 mFadeOutTime = 2.2f;       // 0x54
    f32 mFadeOutTimeShort = 1.0f;  // 0x58
    u32 _5c;                       // 0x5c
    aal::SimpleTimedFader mFader;  // 0x60

public:
    BgmEntryList* mBgmEntryList = nullptr;  // 0x78

private:
    sead::ExpHeap* mWorkHeap = nullptr;  // 0x80
    /// BGM playback state. Bit 0 is set once the BGM has started fading in; bits 1 and 2 are
    /// pending start/stop requests that the per-frame update processes before it touches the
    /// BGM group, the fader or the priority list.
    u8 mFlags = 0;  // 0x88
    /// While set, calc() does not update the BGM group, the fader or the priority list.
    /// Bit 0x08 is set while the sound is paused for pause type 4 and bit 0x10 for pause
    /// type 5 (see setSoundPausedByType).
    u8 mPauseFlags = 0;          // 0x89
    u8 _8a[6];                   // 0x8a
    sead::ListImpl mActiveList;  // 0x90
    sead::FreeList mFreeList;    // 0xa8
    u32 mMaxNum = 0;             // 0xb8
    // Free-list storage for 16 entries ({ BgmSLinkUser* mKey; sead::ListNode mListNode; }).
    u8 mNodePool[16 * 0x18];    // 0xbc
    BgmSLinkMgr* mBgmSLinkMgr;  // 0x240
    u16 mFlags2;                // 0x248
};
KSYS_CHECK_SIZE_NX150(BgmMgr, 0x250);

inline BgmMgr::BgmInstance::BgmInstance()
    : mHandle(0), mHandleId(0), mPlayId(0), mVolume(1.0f), mState(0), mIsActive(false), mHandle2(0),
      mHandle2Id(0), mIsUsed(false) {}

inline BgmMgr::BgmHandle::BgmHandle() : mPan(0.0f), mMode(0) {}

}  // namespace ksys::snd
