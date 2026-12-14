#pragma once

#include <heap/seadDisposer.h>

#include "KingSystem/Utils/Types.h"

namespace uking {

class PauseCtrl {
    SEAD_SINGLETON_DISPOSER(PauseCtrl)
    PauseCtrl() = default;
    virtual ~PauseCtrl();

public:
    /// Returns whether the scene must not be frozen even when a pause is requested.
    bool doNotFreezeScene();

    /// Returns whether any pause flag is currently set.
    bool hasAnyFlag() const;

    /// Returns whether pause flag @a flag is set.
    bool testFlag(s32 flag) const;

    /// Sets or clears pause flag @a flag.
    void setFlag(s32 flag, bool value);

private:
    s32 _28 = 0;  // 0x28
    u8 _2c = 0;   // 0x2c
    u8 _2d = 0;   // 0x2d
    u8 _2e = 0;   // 0x2e
    u8 _2f = 0;   // 0x2f
    u8 _30 = 0;   // 0x30
};
KSYS_CHECK_SIZE_NX150(PauseCtrl, 0x38);

}  // namespace uking
