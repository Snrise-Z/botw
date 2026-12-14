#pragma once

#include <math/seadVector.h>
#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterFormSetCapsule : public CharacterFormSet {
    SEAD_RTTI_OVERRIDE(CharacterFormSetCapsule, CharacterFormSet)
public:
    ~CharacterFormSetCapsule() override;

private:
    /// Capsule dimensions for each of the two forms.
    f32 mRadius0;  // 0x1c
    f32 mRadius1;  // 0x20
    f32 mHeight0;  // 0x24
    f32 mHeight1;  // 0x28
    /// Capsule vertex offsets for form 0 and 1.
    sead::Vector3f mForm0VertexA;  // 0x2c
    sead::Vector3f mForm1VertexA;  // 0x38
    sead::Vector3f mForm0VertexB;  // 0x44
    sead::Vector3f mForm1VertexB;  // 0x50
    /// Current position of the capsule; the vertex offsets are applied relative to it.
    sead::Vector3f mPosition;  // 0x5c
};
KSYS_CHECK_SIZE_NX150(CharacterFormSetCapsule, 0x68);

}  // namespace ksys::phys
