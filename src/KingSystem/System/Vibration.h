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

    /// Sets the strength of the vibration with the given id. Ids outside [0, 3] and negative
    /// strengths are ignored.
    void setStrength(s32 id, f32 strength);

private:
    u8 _28[0x898];  // 0x28
};
KSYS_CHECK_SIZE_NX150(Vibration, 0x8c0);

}  // namespace ksys
