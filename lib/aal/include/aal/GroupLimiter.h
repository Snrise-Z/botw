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
    // State that no decompiled function reads yet; only the constructor initialises it.
    u8 _58[0x6];  // 0x58
    s32 _60;      // 0x60
    u16 _64;      // 0x64
    s32 _68;      // 0x68
    s32 _6c;      // 0x6c
    f32 _70;      // 0x70
    f32 _74;      // 0x74
    f32 _78;      // 0x78
    bool _7c;     // 0x7c
    s32 _80;      // 0x80
};
KSYS_CHECK_SIZE_NX150(GroupLimiter, 0x88);

}  // namespace aal
