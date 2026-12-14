#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include "KingSystem/Utils/Types.h"

namespace sead {
class PrimitiveDrawer;
}

namespace ksys::snd {

/// Holds the reverb parameters of a reverb area and registers the area with the sound manager.
class SoundReverbArea {
public:
    SoundReverbArea();
    virtual ~SoundReverbArea() = default;

    void setReverbSendAdd(f32 value);
    void setReverbTimeAdd(f32 value);
    void setEarlyReflectionFeedbackAdd(f32 value);
    void setRoomHfAdd(f32 value);
    void setReverbAdd(f32 value);
    void setMerginDistance(f32 value);
    void setFadeLevel(f32 value);
    void setEnabled(u32 value);

    virtual void drawDebugShape_(sead::PrimitiveDrawer* drawer, bool drawOuter, bool drawInner) {}

protected:
    f32 mReverbSendAdd;               // 0x08
    f32 mReverbTimeAdd;               // 0x0c
    f32 mEarlyReflectionFeedbackAdd;  // 0x10
    f32 mRoomHfAdd;                   // 0x14
    f32 mReverbAdd;                   // 0x18
    f32 mMerginDistance;              // 0x1c
    f32 mFadeLevel;                   // 0x20
    u32 mEnabled;                     // 0x24
    /// Node used by SoundReverbAreaMgr to link registered areas.
    sead::ListNode mListNode;  // 0x28
};
KSYS_CHECK_SIZE_NX150(SoundReverbArea, 0x38);

}  // namespace ksys::snd
