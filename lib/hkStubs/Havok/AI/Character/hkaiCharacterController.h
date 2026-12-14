#pragma once

#include <basis/seadTypes.h>

/// Partial stub. Only the parts used by the game's NavMeshCharacter are modelled.
class hkaiCharacterController {
private:
    u8 _0[0xc];  // 0x00
public:
    /// Upper bound for the character's movement speed.
    f32 mMaxSpeed;  // 0x0c

private:
    u8 _10[0x14];  // 0x10
public:
    /// The character's current movement speed.
    f32 mSpeed;  // 0x24
};
