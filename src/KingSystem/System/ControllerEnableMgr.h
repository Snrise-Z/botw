#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class ControllerEnableMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(ControllerEnableMgr)

public:
    virtual ~ControllerEnableMgr();
};

}  // namespace uking
