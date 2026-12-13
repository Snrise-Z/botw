#pragma once

#include <basis/seadTypes.h>

namespace ksys::snd {

/// Controls the "slow" sound expression that is applied while the game is in slow motion.
/// Only the members and methods used by decompiled code are modelled.
class ExpressionSoundCtrl {
public:
    /// Starts the slow expression effect described by `type`.
    void startSlow(s64 type);
    /// Ends the slow expression effect.
    void endSlow(s64 type);
    /// Ends the slow expression effect if it is still playing.
    void endSlowIfActive();

    s32 getState() const { return mState; }

private:
    u8 _00[0x30];
    s32 mState;  // 0x30
};

}  // namespace ksys::snd
