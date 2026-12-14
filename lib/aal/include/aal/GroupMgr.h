#pragma once

#include <prim/seadSafeString.h>

namespace aal {

class Group;
class SoundGroup;

/// Manages the sound groups. Only the methods called from decompiled code are modelled.
class GroupMgr {
public:
    void calc();
    void resetDuckingVolume();

    void updateActiveSoundLimiterStructure();
    void updateRequestSoundLimiterStructure();
    void updateRequestIntervalLimiterStructure();

    Group* findGroup(const sead::SafeStringBase<char>& name) const;

    /// Name of the placeholder group that a group is temporarily attached to.
    static const sead::SafeStringBase<char>& getDummyGroupName();

    /// Group used when a sound source is not explicitly assigned to one.
    SoundGroup* getDefaultGroup() const { return mDefaultGroup; }

private:
    u8 _00[0x18];               // 0x00
    SoundGroup* mDefaultGroup;  // 0x18
};

}  // namespace aal
