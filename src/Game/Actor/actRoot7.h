#pragma once

#include <heap/seadDisposer.h>

namespace uking::act {

/// Root of the actor AI tree. Only the singleton machinery is modelled so far.
class Root7 {
    SEAD_SINGLETON_DISPOSER(Root7)
public:
    virtual ~Root7();
};

}  // namespace uking::act
