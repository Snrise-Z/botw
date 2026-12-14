#pragma once

#include <prim/seadSafeString.h>

namespace aal {

class Group;

/// Manages the sound groups. Only the methods called from decompiled code are modelled.
class GroupMgr {
public:
    void calc();
    void resetDuckingVolume();

    void updateActiveSoundLimiterStructure();
    void updateRequestSoundLimiterStructure();
    void updateRequestIntervalLimiterStructure();

    Group* findGroup(const sead::SafeStringBase<char>& name) const;
};

}  // namespace aal
