#pragma once

namespace aal {

/// Manages the sound groups. Only the methods called from decompiled code are modelled.
class GroupMgr {
public:
    void calc();
    void resetDuckingVolume();
};

}  // namespace aal
