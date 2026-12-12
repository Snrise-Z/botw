#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class RuneMgr {
    SEAD_SINGLETON_DISPOSER(RuneMgr)

public:
    virtual ~RuneMgr();
};

}  // namespace uking
