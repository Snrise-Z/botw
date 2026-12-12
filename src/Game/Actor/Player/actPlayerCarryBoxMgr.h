#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// Manager for the boxes the player uses to carry items around.
// TODO: incomplete. Only the singleton disposer has been decompiled so far.
class PlayerCarryBoxMgr {
    SEAD_SINGLETON_DISPOSER(PlayerCarryBoxMgr)

public:
    virtual ~PlayerCarryBoxMgr();
};

}  // namespace uking
