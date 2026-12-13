#pragma once

#include <Havok/Physics2012/Utilities/CharacterControl/CharacterState/hkpCharacterState.h>
#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterStateClimbing : public hkpCharacterState {
public:
    CharacterStateClimbing();
    ~CharacterStateClimbing() override;
};
KSYS_CHECK_SIZE_NX150(CharacterStateClimbing, 0x10);

}  // namespace ksys::phys
