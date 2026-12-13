#pragma once

#include <Havok/Physics2012/Dynamics/Collide/ContactListener/hkpContactListener.h>
#include <math/seadVector.h>
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class CharacterController;

class CharacterControllerContactListener : public hkpContactListener {
public:
    explicit CharacterControllerContactListener(CharacterController* controller);
    ~CharacterControllerContactListener() override;

private:
    CharacterController* mController;           // 0x08
    u64 _10{};                                  // 0x10
    MaterialMask mMaterialMask0{0u};            // 0x18
    MaterialMask mMaterialMask1{0u};            // 0x30
    sead::Vector3f _48 = sead::Vector3f::zero;  // 0x48
    sead::Vector3f _54 = sead::Vector3f::zero;  // 0x54
    u64 _60{0x1f00000000};                      // 0x60
    u64 _68{};                                  // 0x68
    bool _70{};                                 // 0x70
    sead::Vector3f _74 = sead::Vector3f::zero;  // 0x74
    sead::Vector3f _80 = sead::Vector3f::zero;  // 0x80
    sead::Vector3f _8c = sead::Vector3f::zero;  // 0x8c
    sead::Vector3f _98 = sead::Vector3f::zero;  // 0x98
    u8 _a4[0x4];                                // 0xa4
};
KSYS_CHECK_SIZE_NX150(CharacterControllerContactListener, 0xa8);

}  // namespace ksys::phys
