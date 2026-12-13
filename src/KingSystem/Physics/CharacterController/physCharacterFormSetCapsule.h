#pragma once

#include <math/seadVector.h>
#include "KingSystem/Physics/CharacterController/physCharacterFormSet.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterFormSetCapsule : public CharacterFormSet {
    SEAD_RTTI_OVERRIDE(CharacterFormSetCapsule, CharacterFormSet)
public:
    explicit CharacterFormSetCapsule(f32 scale);
    ~CharacterFormSetCapsule() override;

private:
    f32 _1c;             // 0x1c
    f32 _20;             // 0x20
    f32 _24;             // 0x24
    f32 _28;             // 0x28
    sead::Vector3f _2c;  // 0x2c
    sead::Vector3f _38;  // 0x38
    sead::Vector3f _44;  // 0x44
    sead::Vector3f _50;  // 0x50
    f32 _5c;             // 0x5c
    f32 _60;             // 0x60
    f32 _64;             // 0x64
};
KSYS_CHECK_SIZE_NX150(CharacterFormSetCapsule, 0x68);

}  // namespace ksys::phys
