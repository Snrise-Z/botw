#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>

namespace aal {

/// Arbitrates the sound sources that are playing. Only the members and methods used by
/// decompiled code are modelled.
class Arbiter : public sead::hostio::Node {
public:
    /// Framerate counter that is advanced once per calc.
    s32 getFrame() const { return mFrame; }

private:
    /* 0x08 */ s32 mFrame;
};

}  // namespace aal
