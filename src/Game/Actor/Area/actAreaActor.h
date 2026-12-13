#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
class MaterialMask;
class RigidBody;
}  // namespace ksys::phys

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Base class for actors whose collision is modelled by an area shape.
class AreaActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaActor, ksys::act::Actor)
public:
    explicit AreaActor(const CreateArg& arg);

    // Slot 64: overrides the base virtual that actActor.h currently calls Actor::initMaybe.
    void initMaybe() override;

    void preDelete2_(const PreDeleteArg& arg) override;

    /// Returns the rigid body that is used for the area's collision.
    ksys::phys::RigidBody* getColBody();

    // New virtuals, in vtable order (slots 148-153).
    virtual void notifyAreaColLinkedActors();
    virtual void setUpColBody(ksys::phys::RigidBody* body);
    virtual void setUpMaterialMask();
    virtual void setUpContactLayers();
    virtual ksys::phys::ContactLayer getContactLayer() const;
    virtual void m153();

    /// Returns the collision info of the actor acquired by the accessor, or nullptr if there is
    /// none. Used by the area observers.
    static ksys::phys::CollisionInfo*
    getField848(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the contact point info of the actor acquired by the accessor, or nullptr if there
    /// is none. Used by the area observers.
    static ksys::phys::ContactPointInfo*
    getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

protected:
    /// Applies the material mask through the registered mask delegate.
    void applyMaterialMask(ksys::phys::MaterialMask& mask);

    /// Marks the collision as not set up yet so that it will be rebuilt on the next calc tick.
    void resetCollisionSetUp();

    /* 0x840 */ ksys::phys::RigidBody* mRigidBody = nullptr;
    /* 0x848 */ ksys::phys::CollisionInfo* mCollisionInfo = nullptr;
    /* 0x850 */ ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    /* 0x858 */ ksys::act::BaseProcLink mBaseProcLink;
    /* 0x868 */ sead::Vector3f mShapeScale{1, 1, 1};
    /* 0x878 */ void* _878 = nullptr;
    /* 0x880 */ void* _880 = nullptr;
    /* 0x888 */ u8 _888 = 0x05;
    /* 0x889 */ u8 _889 = 0x04;
    /* 0x88a */ u8 mCollisionSetUp = 0x02;
    /* 0x88b */ u8 _88b = 0x00;
    /// Set once the sensor receiver and contact layers have been configured.
    /* 0x88c */ u8 mContactLayersEnabled = 0;
    /* 0x88d */ u8 _88d = 0;
};
KSYS_CHECK_SIZE_NX150(AreaActor, 0x890);

}  // namespace uking::act
