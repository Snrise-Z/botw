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
    CharacterController* mController;  // 0x08
    /// Whether to apply the vertical velocity bias; set by the character controller together with
    /// mBiasDirectionEnabled.
    u32 mBiasEnabled{};                                      // 0x10
    u32 mContactPointCount{};                                // 0x14
    MaterialMask mMaterialMask0{0u};                         // 0x18
    MaterialMask mMaterialMask1{0u};                         // 0x30
    sead::Vector3f mContactNormal = sead::Vector3f::zero;    // 0x48
    sead::Vector3f mContactPosition = sead::Vector3f::zero;  // 0x54
    f32 mMinDistance{};                                      // 0x60
    /// Contact layer of the rigid body the current contact point was found on.
    u32 mContactLayer{0x1f};   // 0x64
    bool mIsNearestContact{};  // 0x68
    bool mContactProcessed{};  // 0x69
    /// Whether the bias also adjusts the contact direction; set by the controller.
    bool mBiasDirectionEnabled{};                           // 0x6a
    bool mHasContactDirection{};                            // 0x6b
    bool mNormalizedDirection{};                            // 0x6c
    bool mHasGroundNormal{};                                // 0x6d
    bool mSensorContact{};                                  // 0x6e
    bool mNearGround{};                                     // 0x6f
    bool mOnGround{};                                       // 0x70
    u8 _71[0x74 - 0x71];                                    // 0x71
    sead::Vector3f mAccumDirection = sead::Vector3f::zero;  // 0x74
    sead::Vector3f mUp = sead::Vector3f::ey;                // 0x80
    sead::Vector3f mForward = sead::Vector3f::ez;           // 0x8c
    sead::Vector3f mAccumNormal = sead::Vector3f::zero;     // 0x98
};
KSYS_CHECK_SIZE_NX150(CharacterControllerContactListener, 0xa8);

}  // namespace ksys::phys
