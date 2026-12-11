#pragma once

#include <heap/seadDisposer.h>

namespace uking {

class PauseCtrl {
    SEAD_SINGLETON_DISPOSER(PauseCtrl)
    PauseCtrl() = default;
    virtual ~PauseCtrl();
};

}  // namespace uking
