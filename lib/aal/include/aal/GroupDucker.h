#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <container/seadOffsetList.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2ResourceAccessorSLink.h>

#include "KingSystem/Utils/Types.h"

#include "aal/TimedFader.h"

namespace sead {
class Heap;
}

namespace aal {

class Group;
class IDuckingSource;

/// Ducks the sounds of target groups while an IDuckingSource is active.
class GroupDucker : public sead::hostio::Node {
public:
    friend class GroupMgr;

    /// Ducking parameters for a single target group.
    struct TargetSettings {
        f32 mDuckVolume;           // 0x00
        f32 mDuckFadeTime;         // 0x04
        f32 mRestoreFadeTime;      // 0x08
        FadeCurveType mCurveType;  // 0x0c
    };
    KSYS_CHECK_SIZE_NX150(TargetSettings, 0x10);

    /// Global ducking parameters.
    struct Settings {
        f32 mDuckDelay;     // 0x00
        f32 mRestoreDelay;  // 0x04
        f32 mDuckDuration;  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Settings, 0x0c);

    explicit GroupDucker(IDuckingSource* source);
    virtual ~GroupDucker();

    void initialize(sead::Heap* heap);
    void finalize();
    void setup(const Settings& settings);

    void calc();
    void suspend();
    void resetState();

    bool createAndAddTarget(Group* group, const TargetSettings& settings, sead::Heap* heap);
    bool createAndAddTarget(const sead::SafeStringBase<char>& name, const TargetSettings& settings,
                            sead::Heap* heap);
    void removeAndDestroyAllTargets();

private:
    enum class State : s32 {
        Idle = 0,
        DuckDelay = 1,
        Ducking = 2,
        UnduckDelay = 3,
        Unducking = 4,
        DuckFinished = 5,
        Suspended = 6,
    };

    /// A group whose sounds are ducked by this ducker.
    class Target {
    public:
        Target();

        bool isFaderMoving() const;
        f32 getFaderVolume() const;

        Group* mGroup;             // 0x00
        TargetSettings mSettings;  // 0x08
        TimedFader mFader;         // 0x18
        sead::ListNode mListNode;  // 0x40
    };
    KSYS_CHECK_SIZE_NX150(Target, 0x50);

    void updateStartEnd_();
    void updateState_();

    bool mInitialized;                  // 0x08
    Settings mSettings;                 // 0x0c
    State mState;                       // 0x18
    IDuckingSource* mSource;            // 0x20
    sead::OffsetList<Target> mTargets;  // 0x28
    f32 mStateTime;                     // 0x40
    f32 mDuckingTime;                   // 0x44
};
KSYS_CHECK_SIZE_NX150(GroupDucker, 0x48);

}  // namespace aal
