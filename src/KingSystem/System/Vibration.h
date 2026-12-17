#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace ksys {

// TODO: incomplete.
class Vibration {
    SEAD_SINGLETON_DISPOSER(Vibration)

public:
    Vibration();
    virtual ~Vibration();

    /// Stops every vibration pattern that is currently playing.
    void stop();

private:
    u8 _28[0x898];  // 0x28
};
KSYS_CHECK_SIZE_NX150(Vibration, 0x8c0);

}  // namespace ksys
