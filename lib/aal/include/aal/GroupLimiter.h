#pragma once

#include <basis/seadTypes.h>
#include <container/seadOffsetList.h>

#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace aal {

class ActiveSoundLimiter;
class Group;
class RequestIntervalLimiter;
class RequestSoundLimiter;
class SoundSource;

/// Enforces the active and request sound limits of a group.
class GroupLimiter {
public:
    friend class GroupMgr;
    friend class SoundGroup;

    GroupLimiter();
    virtual ~GroupLimiter();

    void initialize(Group* group, sead::Heap* heap);
    void finalize();
    void calc();

    void calcActiveSoundLimit();
    void calcRequestSoundLimit();
    bool limitRequestInterval(SoundSource* source);

    void updateUpperActiveSoundLimitList();
    void updateUpperRequestSoundLimitList();
    void updateUsingRequestIntervalLimiter();

    bool addToActiveSoundLimitList(sead::OffsetList<SoundSource>* list);
    bool addToRequestSoundLimitList(SoundSource* source);

    void setActiveSoundLimiter(ActiveSoundLimiter* limiter, sead::OffsetList<SoundSource>* list);
    void setRequestSoundLimiter(RequestSoundLimiter* limiter, sead::OffsetList<SoundSource>* list);
    void setRequestIntervalLimiter(RequestIntervalLimiter* limiter);

private:
    bool mInitialized;                                           // 0x08
    Group* mGroup;                                               // 0x10
    ActiveSoundLimiter* mActiveSoundLimiter;                     // 0x18
    RequestSoundLimiter* mRequestSoundLimiter;                   // 0x20
    RequestIntervalLimiter* mRequestIntervalLimiter;             // 0x28
    sead::OffsetList<SoundSource>* mActiveSoundLimitList;        // 0x30
    sead::OffsetList<SoundSource>* mRequestSoundLimitList;       // 0x38
    sead::OffsetList<SoundSource>* mUpperActiveSoundLimitList;   // 0x40
    sead::OffsetList<SoundSource>* mUpperRequestSoundLimitList;  // 0x48
    RequestIntervalLimiter* mUsingRequestIntervalLimiter;        // 0x50

    /// The limiter configuration read from the group resource parameters. It is only initialised
    /// to its defaults so far; no decompiled function reads it back yet.
    s32 mActiveSoundLimiterType;        // 0x58
    bool mHasRequestSoundLimiter;       // 0x5c
    bool mHasRequestIntervalLimiter;    // 0x5d
    s32 mActiveSoundLimit;              // 0x60
    u8 mActiveStopInsteadOfVirtualize;  // 0x64
    u8 mActiveIgnoreStopOrVirtual;      // 0x65
    s32 mRequestSoundLimit;             // 0x68
    s32 mRequestStartDelayCount;        // 0x6c
    f32 mRequestStartDelayTime;         // 0x70
    f32 mRequestVolumeRatio;            // 0x74
    f32 mRequestPriorityRatio;          // 0x78
    u8 mRequestIgnoreStopOrVirtual;     // 0x7c
    f32 mRequestInterval;               // 0x80
};
KSYS_CHECK_SIZE_NX150(GroupLimiter, 0x88);

}  // namespace aal
