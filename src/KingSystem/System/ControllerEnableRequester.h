#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class ControllerEnableRequester {
    SEAD_SINGLETON_DISPOSER(ControllerEnableRequester)

public:
    virtual ~ControllerEnableRequester();
};

}  // namespace uking
