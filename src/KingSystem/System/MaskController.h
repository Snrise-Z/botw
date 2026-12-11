#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class MaskController {
    SEAD_SINGLETON_DISPOSER(MaskController)

public:
    virtual ~MaskController();
};

}  // namespace uking
