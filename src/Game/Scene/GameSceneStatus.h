#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer destructor is implemented so far.
class GameSceneStatus {
    SEAD_SINGLETON_DISPOSER(GameSceneStatus)

public:
    virtual ~GameSceneStatus();
};

}  // namespace uking
