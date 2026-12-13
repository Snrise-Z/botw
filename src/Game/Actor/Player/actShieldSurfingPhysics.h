#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actPlayerLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physCollisionInfo.h"
#include "KingSystem/Physics/System/physContactPointInfo.h"
#include "KingSystem/Physics/physLayerMaskBuilder.h"
#include "KingSystem/Physics/physMaterialMask.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::as {
class ASList;
}

namespace uking::act {

/// Handles the physics of the shield used to surf on the ground.
class ShieldSurfingPhysics {
public:
    virtual ~ShieldSurfingPhysics();

    /// Scratch state describing the contacts found around the shield-surfing body.
    struct GroundContactInfo {
        ksys::act::PlayerLink* mPlayerLink;  // 0x00
        ksys::as::ASList* mASList;           // 0x08
        bool mGrounded;                      // 0x10
        u8 _11[3];                           // 0x11
        /// Left stick input, cached for other stages of the physics update.
        sead::Vector2f mLeftStick;    // 0x14
        sead::Vector2f mLeftStick2;   // 0x1c
        u8 _24[0x34];                 // 0x24
        sead::Vector3f mBasisX;       // 0x58
        sead::Vector3f mBasisY;       // 0x64
        sead::Vector3f mBasisZ;       // 0x70
        u8 _7c[0x24];                 // 0x7c
        sead::Matrix34f mTransform;   // 0xa0
        f32 mImpulse;                 // 0xd0
        sead::Matrix34f mTransform2;  // 0xd4
        /// Set when one of the contacts belongs to an actor with the shield-surf tag.
        bool mHasTaggedContact;  // 0x104
        u8 _105[3];              // 0x105
    };
    KSYS_CHECK_SIZE_NX150(GroundContactInfo, 0x108);

    /// Inspects the shield body's contacts to determine the ground normal, whether the
    /// shield is resting on a steep slope and how hard the shield is being pressed down.
    void analyzeGroundContacts(GroundContactInfo* info, ksys::act::PlayerLink* link);

private:
    ksys::phys::RigidBody* mRigidBody;                      // 0x08
    ksys::phys::RigidBody* mCharacterRigidBody;             // 0x10
    ksys::phys::ContactPointInfo* mContactPointInfo;        // 0x18
    ksys::phys::CollisionInfo* mCollisionInfo;              // 0x20
    ksys::phys::CharacterController* mCharacterController;  // 0x28
    u8 _30[0x44];                                           // 0x30
    u32 mFlags;                                             // 0x74
    u8 _78[0x60];                                           // 0x78
    sead::Vector3f mGroundNormal;                           // 0xd8
    sead::Vector3f mSteepGroundNormal;                      // 0xe4
    sead::Vector3f mVelocity;                               // 0xf0
    sead::Vector3f mFC;                                     // 0xfc
    f32 mMaxContactHeight;                                  // 0x108
    u32 m10c;                                               // 0x10c
    ksys::phys::LayerMaskBuilder mLayerMaskBuilder;         // 0x110
    u32 mStrongImpact;                                      // 0x128
    sead::Vector3f mImpactNormal;                           // 0x12c
    ksys::phys::MaterialMask mMaterialMask;                 // 0x138
    u8 _150[0x48];                                          // 0x150
};
KSYS_CHECK_SIZE_NX150(ShieldSurfingPhysics, 0x198);

}  // namespace uking::act
