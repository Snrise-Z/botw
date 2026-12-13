#pragma once

#include <heap/seadDisposer.h>

namespace uking::act {

/// Holds the camera actors. Only the singleton machinery is modelled so far.
class CameraActorHolder {
    SEAD_SINGLETON_DISPOSER(CameraActorHolder)
public:
    virtual ~CameraActorHolder();
};

}  // namespace uking::act
