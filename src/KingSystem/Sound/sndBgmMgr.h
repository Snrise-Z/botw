#pragma once

#include <aal/Handle.h>
#include <aal/ISpeakerBalanceSupplier.h>
#include <aal/SimpleTimedFader.h>
#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <container/seadFreeList.h>
#include <container/seadListImpl.h>
#include <container/seadSafeArray.h>
#include <heap/seadExpHeap.h>
#include <heap/seadHeap.h>
#include <math/seadMathCalcCommon.h>
#include <prim/seadBitFlag.h>
#include <prim/seadEnum.h>
#include <xlink2/xlink2HandleSLink.h>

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

/// Type and value names inferred from the scene commands and BgmMgr's fade selection.
/// NoFade starts immediately but still uses a 0.1 second fade when stopping.
SEAD_ENUM(BgmFadeType, NoFade, Normal, Short)
KSYS_CHECK_SIZE_NX150(BgmFadeType, 0x4);

/// Manages the BGM playback state, the per-slot BGM instances and the registered BGM links.
// FIXME: the pending load list and pause state are only partially understood.
class BgmMgr {
public:
    BgmMgr();
    virtual ~BgmMgr();

    void init(sead::Heap* heap, sead::Heap* heap2);

    /// Allocates the priority list and the music information table.
    virtual void initWork(sead::Heap* heap);

    BgmGroup* getCurrentGroup() const { return mBgmGroup; }
    s32 getNumPlayingUsers() const;

    /// Stop the group and all entries, including those not subject to scene fades.
    void stopAll();
    void clear();
    void startPending();

    /// Normal uses the configured fade-in time; other modes start the group immediately.
    void start(BgmFadeType fade_type);

    /// Fades out the currently playing group and clears the pending start request.
    void stop(BgmFadeType fade_type);

    /// Apply scene fades to active entries that need observation.
    void startEntries(BgmFadeType fade_type);
    void stopEntries(BgmFadeType fade_type);

private:
    friend class BgmSLinkUser;
    friend BgmPriorityList* getBgmPriorityList();

    enum Flag : u8 {
        GroupStarted = 1 << 0,
        GroupStartPending = 1 << 1,
        EntryStartPending = 1 << 2,
    };

    f32 getFadeOutTime(BgmFadeType fade_type) const;
    void restartFader(f32 fade_sec);

    /// Per-slot BGM playback state.
    /// NOTE: the class name is inferred; it is not named in uking_functions.csv.
    class BgmInstance {
    public:
        BgmInstance();
        virtual ~BgmInstance() = default;

        void bind(BgmSLinkUser* owner, xlink2::HandleSLink& handle);
        void reset();
        bool calc(const BgmSLinkUser* owner);
        bool isValidFor(const BgmSLinkUser* owner);
        bool isLinked() const { return mInstanceNode.isLinked(); }
        void stop(f32 fade_sec);
        void setTrackVolume(s32 track, f32 volume);
        void setVolume(f32 volume) { mVolume = volume < 0.0f ? 0.0f : volume; }
        void setPan(f32 pan) { mPan = sead::Mathf::clamp(pan, -1.0f, 1.0f); }

    private:
        enum Flag : u8 {
            /// Field battle keeps the ending instance when stopping the main part.
            KeepOnMainStop = 1 << 0,
        };

        BgmSLinkUser* mOwner;
        xlink2::HandleSLink mHandle;
        f32 mVolume;
        f32 mPan;
        sead::SafeArray<f32, 4> mTrackVolumes;
        sead::BitFlag8 mFlags;
        sead::ListNode mInstanceNode;
        bool mDumpedVirtualizedSource;
    };
    KSYS_CHECK_SIZE_NX150(BgmInstance, 0x58);

    BgmInstance* getFreeInstance();

    bool isSurroundEnabled() const;
    f32 getSurroundFrontVolume() const;
    f32 getSurroundRearVolume() const;

    /// Per-slot sound handle; supplies the speaker balance for the playing BGM.
    /// NOTE: the class name is inferred; it is not named in uking_functions.csv.
    class BgmHandle : public aal::ISpeakerBalanceSupplier {
    public:
        BgmHandle();
        ~BgmHandle() override = default;

        /// Called with a live handle after the sound source has accepted its asset info.
        void bind(const aal::Handle& handle);
        bool isActive() const { return mHandle.isActive(); }

        // 0x7100ff8e90 (no-op) and 0x7100ff8cc0.
        void calcSpeakerBalance(aal::SpeakerChannelVolume* out, aal::DeviceType device,
                                s32 channelIndex, f32 volume) override;
        void calcSpeakerBalance(aal::SpeakerChannelVolume* out, aal::DeviceType device,
                                s32 channel_index, s32 speaker_index, f32 volume) override;

    private:
        f32 mPan;
        s32 mChannelNum;
        aal::Handle mHandle;
    };
    KSYS_CHECK_SIZE_NX150(BgmHandle, 0x20);

    BgmHandle* getFreeHandle();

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
    sead::BitFlag8 mFlags;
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
    : mOwner(nullptr), mVolume(1.0f), mPan(0.0f), mDumpedVirtualizedSource(false) {}

inline BgmMgr::BgmHandle::BgmHandle() : mPan(0.0f), mChannelNum(0) {}

}  // namespace ksys::snd
