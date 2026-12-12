#pragma once

#include <basis/seadTypes.h>

namespace ksys::act::ai {
class ActionBase;
}

namespace uking::act {

/// Secondary base of the camera action classes; gives them access to the active camera.
class CameraAccessor {
public:
    explicit CameraAccessor(ksys::act::ai::ActionBase* owner) : mOwner(owner) {}
    virtual ~CameraAccessor() = default;

protected:
    ksys::act::ai::ActionBase* mOwner;  // 0x08
};

}  // namespace uking::act
