#pragma once

#include <heap/seadDisposer.h>

namespace ksys {

// TODO: incomplete. Only the singleton disposer is implemented so far.
class Vibration {
    SEAD_SINGLETON_DISPOSER(Vibration)

public:
    virtual ~Vibration();
};

}  // namespace ksys
