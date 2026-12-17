#pragma once

namespace uking::action {

/// Base class of the camera state entries used by the camera actions. The default callback does
/// nothing; derived entries override it to drive their callback.
class CameraStateEntry {
public:
    CameraStateEntry() = default;
    virtual ~CameraStateEntry() = default;

    virtual void invokeCallback();
};

}  // namespace uking::action
