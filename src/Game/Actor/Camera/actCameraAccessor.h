#pragma once

#include <basis/seadTypes.h>

namespace ksys::act::ai {
class Action;
}

namespace uking::act {

/// Provides camera-related helpers to camera actions by keeping a back reference to its owner.
class CameraAccessor {
public:
    explicit CameraAccessor(ksys::act::ai::Action* action);
    virtual ~CameraAccessor() = default;

private:
    ksys::act::ai::Action* mAction;  // 0x8
};

}  // namespace uking::act
