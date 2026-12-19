#pragma once

#include <math/seadMatrix.h>
#include <xlink2/xlink2HandleELink.h>
#include <xlink2/xlink2HandleSLink.h>

#include "KingSystem/Utils/Types.h"

namespace aal {
class Shape;
}

namespace sead {
class Heap;
}

namespace ksys::phys {
class CapsuleRigidBody;
}

namespace ksys::world {

class ElementDirectionalWind;

/// A capsule-shaped volume used by the wind control actions to apply wind to actors.
class WindCapsule {
public:
    WindCapsule();
    virtual ~WindCapsule();

    /// Creates the capsule's rigid body and shape.
    void init(sead::Heap* heap);
    /// Removes the capsule from the physics world and fades its effect and sound links.
    void deinit(bool resetLinks);
    /// Moves the capsule to @a matrix and updates its dimensions and wind effect strength.
    void update(const sead::Matrix34f& matrix, f32 length, f32 radius, f32 scale);
    /// Returns whether the capsule's rigid body (if any) has already left the physics world.
    bool updateForPreDelete();
    void setIsAscending(bool is_ascending) { mIsAscending = is_ascending; }

private:
    ElementDirectionalWind* mElement;    // 0x08
    phys::CapsuleRigidBody* mRigidBody;  // 0x10
    u8 mFlags;                           // 0x18
    f32 mScale;                          // 0x1c
    sead::Matrix34f mMatrix;             // 0x20
    f32 mLength;                         // 0x50
    f32 mRadius;                         // 0x54
    xlink2::HandleELink mELink;          // 0x58
    xlink2::HandleSLink mSLink;          // 0x68
    aal::Shape* mShape;                  // 0x78
    /// Set when the wind generator is "WindGeneratorLength"; selects the "windAscending" link.
    bool mIsAscending;  // 0x80
};
KSYS_CHECK_SIZE_NX150(WindCapsule, 0x88);

}  // namespace ksys::world
