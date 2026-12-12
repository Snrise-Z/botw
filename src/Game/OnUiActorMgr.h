#pragma once

#include <heap/seadDisposer.h>
#include <hostio/seadHostIONode.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class OnUiActorMgr : public sead::hostio::Node {
    SEAD_SINGLETON_DISPOSER(OnUiActorMgr)

public:
    virtual ~OnUiActorMgr();
};

}  // namespace uking
