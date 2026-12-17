#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {

class RigidBody;

class UserTag {
    SEAD_RTTI_BASE(UserTag)
public:
    UserTag() = default;

    /// Called when a rigid body goes beyond the broadphase border.
    /// The default implementation just notifies the rigid body of this callback.
    virtual void onMaxPositionExceeded(RigidBody* body);
    virtual void onImpulse(RigidBody* body_a, RigidBody* body_b, float impulse_a);
    virtual void onBodyShapeChanged(RigidBody* body);
    /// Called when a rigid body is in contact with water.
    virtual void onWaterContact(RigidBody* body);
    virtual const sead::SafeString& getName() const { return sead::SafeString::cEmptyString; }
    /// Called by RigidBody::notifyUserTag with the code of the invalid parameter.
    virtual void onInvalidParameter(RigidBody* rigid_body, int code);
    virtual const sead::SafeString& getName(RigidBody* rigid_body) const {
        return sead::SafeString::cEmptyString;
    }
    virtual ~UserTag() = default;
};
KSYS_CHECK_SIZE_NX150(UserTag, 0x8);

}  // namespace ksys::phys
