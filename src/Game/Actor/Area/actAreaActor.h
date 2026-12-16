#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::phys {
class CollisionInfo;
class ContactPointInfo;
class MaterialMask;
class RigidBody;
}  // namespace ksys::phys

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::action {
class SweepCollision;
}

namespace uking::act {

/// Base class for actors whose collision is modelled by an area shape.
class AreaActor : public ksys::act::Actor {
    SEAD_RTTI_OVERRIDE(AreaActor, ksys::act::Actor)
public:
    /// The shape of the area collision. The values match the names accepted by the "Shape"
    /// map unit parameter.
    enum class Shape : u8 {
        Sphere = 0,
        Box = 1,
        Capsule = 2,
        Cylinder = 3,
        Hull = 4,
        Invalid = 5,
    };

    /// How the area's collision transform is derived.
    enum class TransformSource : u8 {
        /// Hull-shaped areas have no rigid body; the collision transform comes from the body
        /// that getColBody() resolves (if any).
        Hull = 0,
        /// The transform follows the actor referenced by the placement's sensor-bind link.
        LinkedActor = 1,
        /// The transform is taken from the actor's field body group.
        FieldBodyGroup = 2,
        /// The transform is the actor's own transform.
        OwnTransform = 3,
        Invalid = 4,
    };

    explicit AreaActor(const CreateArg& arg);
    ~AreaActor() = default;

    bool shouldInit_() override;
    ksys::act::BaseProc::PreDeletePrepareResult prepareForPreDelete_() override;
    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const PreDeleteArg& arg) override;
    void onJobPush2_(ksys::act::JobType type) override;
    void onEnterCalcInit() override;
    void preCalc() override;
    void postCalc() override;
    int getCalcTiming() override;

    /// Returns the rigid body that is used for the area's collision.
    ksys::phys::RigidBody* getColBody();
    ksys::phys::RigidBody* getColBody() const;

    /// Creates the rigid body that models the area collision.
    void initPhysics(sead::Heap* heap);
    /// Initialises the transform that the area collision follows and selects the transform
    /// source.
    void initColTransform();
    /// Writes the transform that the area collision should follow to @a mtx.
    void getFollowedTransform(sead::Matrix34f* mtx);

    /// Re-reads the "Shape" and scale map unit parameters. Used by the debug UI.
    void reloadPlacementParamsForDebug();

    friend class uking::action::SweepCollision;

    /// Returns the area shape configured by the "Shape" map unit parameter.
    Shape getShape() const;

    // Virtuals introduced by AreaActor, in vtable order.
    virtual void notifyAreaColLinkedActors();
    virtual void setUpColBody(ksys::phys::RigidBody* body);
    virtual void setUpMaterialMask();
    virtual void setUpContactLayers();
    virtual ksys::phys::ContactLayer getContactLayer() const;
    /// Returns the rigid body that generic systems should use for this actor. Areas have no
    /// single body, so this always returns nullptr.
    virtual ksys::phys::RigidBody* getRigidBody();

    /// Returns the collision info of the AreaActor acquired by the accessor, or nullptr if there
    /// is none (or if it is not an AreaActor).
    static ksys::phys::CollisionInfo*
    getCollisionInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns the contact point info of the actor acquired by the accessor, or nullptr if there
    /// is none (or if it is not an AreaActor).
    static ksys::phys::ContactPointInfo*
    getContactPointInfoMaybe(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Returns whether the actor acquired by @a accessor is an AreaActor whose contact layers
    /// have already been configured. The body (0x7100e26eec) has not been decompiled yet; only
    /// its signature is known.
    static bool isContactLayersEnabled(const ksys::act::ActorLinkConstDataAccess& accessor);

    /// Enables or disables characters standing on the area collision.
    void setCharacterStandingOnEnabled(bool enabled);
    bool isCharacterStandingOnEnabled() const;

protected:
    /// Applies the material mask through the registered mask delegate.
    void applyMaterialMask(ksys::phys::MaterialMask& mask);

    /// Marks the collision as not set up yet so that it will be rebuilt on the next calc tick.
    void resetCollisionSetUp();

    void setAreaSphereBodyMaterialMask(ksys::phys::MaterialMask& mask);
    void setAreaCapsuleBodyMaterialMask(ksys::phys::MaterialMask& mask);
    void setAreaCylinderBodyMaterialMask(ksys::phys::MaterialMask& mask);
    void setAreaPolytopeBodyMaterialMask(ksys::phys::MaterialMask& mask);

    /* 0x840 */ ksys::phys::RigidBody* mRigidBody = nullptr;
    /* 0x848 */ ksys::phys::CollisionInfo* mCollisionInfo = nullptr;
    /* 0x850 */ ksys::phys::ContactPointInfo* mContactPointInfo = nullptr;
    /* 0x858 */ ksys::act::BaseProcLink mBaseProcLink;
    /* 0x868 */ sead::Vector3f mShapeScale = sead::Vector3f::ones;
    /// Called to apply the material mask that corresponds to the area shape.
    /* 0x878 */ void (AreaActor::*mMaterialMaskSetter)(ksys::phys::MaterialMask&) = nullptr;
    /* 0x888 */ Shape mShape = Shape::Invalid;
    /* 0x889 */ TransformSource mTransformSource = TransformSource::Invalid;
    /// 0: the collision must be set up again; 1: it is set up; 2: initial state.
    /* 0x88a */ u8 mCollisionSetUp = 2;
    /// Tracks whether the collision currently has a contact. Used to (re)set the job push timer.
    /* 0x88b */ bool mHasContact = false;
    /// Set once the sensor receiver and contact layers have been configured.
    /* 0x88c */ bool mContactLayersEnabled = false;
    /// Set by the debug UI to draw the area collision body in red.
    /* 0x88d */ bool mDebugDrawColBody = false;
};
KSYS_CHECK_SIZE_NX150(AreaActor, 0x890);

}  // namespace uking::act
