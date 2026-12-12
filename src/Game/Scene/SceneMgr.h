#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class SceneMgr {
    SEAD_SINGLETON_DISPOSER(SceneMgr)

public:
    virtual ~SceneMgr();
};

}  // namespace uking
