#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/CharacterState/hkpCharacterState.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterStateFlying : public hkpCharacterState {
public:
    CharacterStateFlying();
    ~CharacterStateFlying() override;

private:
    /// Multiplier applied to the input velocity when this state computes an output velocity.
    f32 mVelocityScale{};  // 0x0c
};
KSYS_CHECK_SIZE_NX150(CharacterStateFlying, 0x10);

}  // namespace ksys::phys
