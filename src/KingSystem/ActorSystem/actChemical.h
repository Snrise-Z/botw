#pragma once

#include <basis/seadTypes.h>

namespace ksys::chm {
class Object;
}

namespace ksys::act {

/// Runtime "chemical" (element) data attached to an actor. Only the fields needed so far are
/// named; the rest is padding.
class Chemical {
public:
    /// Returns the chemical object with the given index, or null if there is no such object.
    chm::Object* getStuff(s32 index);

    /// Turns the element on with the given state; the remaining arguments configure the change.
    void setElementState(s32 state, s32 a1, bool a2, bool a3, bool a4);
    /// Turns the element off again.
    void resetElementState();

    u8 _0[0xc];  // 0x0
    u32 mFlags;  // 0xc

    u8 _10[0x68 - 0x10];  // 0x10
    u32 mElementType;     // 0x68
    u8 _6c[0xc0 - 0x6c];  // 0x6c
    u8 mElementState;     // 0xc0
    // Not touched by any other decompiled function yet; reset by the WillBall AI when it enters.
    u8 _c1[0x14c - 0xc1];       // 0xc1
    f32 mLightningStrikeTimer;  // 0x14c
};

}  // namespace ksys::act
