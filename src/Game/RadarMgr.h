#pragma once

#include <heap/seadDisposer.h>

namespace uking {

// Manager for the Sheikah Sensor / radar search.
// TODO: incomplete. Only the singleton disposer is implemented so far.
class RadarMgr {
    SEAD_SINGLETON_DISPOSER(RadarMgr)

public:
    virtual ~RadarMgr();
};

}  // namespace uking
