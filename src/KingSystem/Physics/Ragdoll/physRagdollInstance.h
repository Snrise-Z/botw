#pragma once

#include <Havok/Physics2012/Dynamics/Constraint/hkpConstraintInstance.h>
#include <container/seadBuffer.h>
#include <hostio/seadHostIONode.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/Physics/physDefines.h"
#include "KingSystem/Utils/Types.h"

class hkaRagdollInstance;
class hkQsTransformf;
class hkRootLevelContainer;

namespace gsys {
struct BoneAccessKey;
class Model;
}  // namespace gsys

namespace sead {
class DirectResource;
}

namespace ksys::phys {

class BoneAccessor;
class ModelBoneAccessor;
class RagdollParam;
class RagdollRigidBody;
class RigidBody;
class SkeletonMapper;
class SystemGroupHandler;
class UserTag;

enum class Fixed : bool;
enum class MarkLinearVelAsDirty : bool;
enum class PreserveVelocities : bool;

// TODO
class RagdollInstance : public sead::hostio::Node {
public:
    enum class SyncToThisBone : bool;

    struct Config {
        float _0;
        float _4;
        float _8;
        float _c;
        float _10;
        float _14;
        hkpConstraintInstance::ConstraintPriority priority = hkpConstraintInstance::PRIORITY_TOI;
    };

    explicit RagdollInstance(SystemGroupHandler* handler);
    virtual ~RagdollInstance();

    bool init(const RagdollParam* param, sead::DirectResource* res, gsys::Model* model,
              sead::Heap* heap);

    bool isAddedToWorld() const;
    void removeFromWorldImmediately();
    void removeFromWorld();
    bool removeFromWorldAndResetLinks();
    bool isAddingToWorld() const;

    void setTransform(const sead::Matrix34f& transform);
    void setScale(float scale);
    void setFixedAndPreserveImpulse(Fixed fixed, MarkLinearVelAsDirty mark_linear_vel_as_dirty);
    void resetFrozenState();
    void setUseSystemTimeFactor(bool use);
    void clearNotStasised(bool clear);
    void setSmallMass(bool set);
    void setFixed(Fixed fixed, PreserveVelocities preserve_velocities);

    ModelBoneAccessor* getModelBoneAccessor() const;

    virtual void genMessage(sead::hostio::Context* context);

    void setUserTag(UserTag* tag);
    void setSystemGroupHandler(SystemGroupHandler* handler);
    /// Sets the ragdoll/model pose blend weight of a bone (or of every bone if index < 0).
    // 0x0000007101221424
    void setBonePoseWeight(int index, float value);
    void setContactPointInfo(ContactPointInfo* info);
    void enableContactLayer(ContactLayer layer);
    void disableContactLayer(ContactLayer layer);
    void setContactAll();
    void setContactNone();
    void setContactAll(int bone_index);
    void setContactNone(int bone_index);

    enum class WorldState {
        AddedToWorld = 0,
        NotAddedToWorld = 2,
    };
    void changeWorldState(WorldState state);
    WorldState getWorldState() const;

    void setExtraRigidBody(RigidBody* body, int bone_index);
    void setGravityFactor(float factor);

    RagdollRigidBody* getBoneRigidBodyByName(const sead::SafeString& name) const;
    int getBoneIndexByModelKey(const gsys::BoneAccessKey& key) const;
    int getBoneIndexByName(const sead::SafeString& name) const;
    int getParentOfBone(int index) const;

    RagdollRigidBody* getParentBoneRigidBody(const RigidBody* body) const;
    int getNumChildBones(const RigidBody* body) const;
    RagdollRigidBody* getChildBoneRigidBody(const RigidBody* body, int index) const;

    sead::Matrix34f getTransform(int bone_index) const;
    sead::Matrix34f getTransformWithCustomYAxis(int bone_index, const sead::Vector3f& y_axis) const;

    int getConstraintIndexByName(const sead::SafeString& name) const;
    int getNumConstraints() const;
    void enableConstraint(int index, bool enable);
    bool isConstraintEnabled(int index) const;

    void setContactLayer(ContactLayer layer);
    /// Sets whether a bone is keyframed.
    /// @param sync_to_this_bone Only used if keyframed = true.
    void setKeyframed(int bone_index, bool keyframed, SyncToThisBone sync_to_this_bone);
    /// Sets the number of frames contacts stay disabled after being added to the world.
    void setContactNoneDuration(u8 value);
    static void setMaximumContactNoneDuration(u8 value);
    void stopForcingKeyframing();

    void update();

    static Config& getConfig();
    auto* getHavokRagdollInstance() const { return mRagdollInstance; }
    auto& getRigidBodies_() { return mBoneRigidBodies; }

private:
    class ScopedPhysicsLock {
    public:
        explicit ScopedPhysicsLock(const RagdollInstance* instance);
        ~ScopedPhysicsLock();

    private:
        const RagdollInstance* mInstance;
        ScopedWorldLock mWorldLock;
    };

    enum class Flag {
        /// Whether every rigid body was moving fast enough on the previous update.
        WasMoving = 0x2,
        /// Whether every rigid body is moving fast enough.
        IsMoving = 0x4,
        /// Whether a ground contact was found by the contact raycasts.
        GroundContactFound = 0x8,
        AddedToWorld = 0x10,
        /// Whether the ragdoll controller has to be reinitialised.
        ControllerNeedsReinit = 0x20,
        /// Whether the Havok pose has been initialised from the model pose.
        PhysicsPoseActive = 0x40,
        /// Whether every ragdoll/model pose blend weight is zero.
        PoseWeightsZero = 0x80,
        /// Whether this instance has been registered with the RagdollInstanceMgr.
        IsRegistered = 0x100,
        /// Whether the gravity factor override should be applied.
        GravityFactorOverrideEnabled = 0x200,
    };

    /// Ground contact information found by the contact raycasts for a single bone.
    struct BoneContact {
        sead::Vector3f position = sead::Vector3f::zero;
        sead::Vector3f normal = sead::Vector3f::zero;
        u16 bone_index = -1;
        u16 parent_bone_index = -1;
    };

    bool doInit(const RagdollParam* param, sead::DirectResource* res, gsys::Model* model,
                sead::Heap* heap);
    void allocateBoneTransforms(int num_bones, sead::Heap* heap);
    void finalize();
    void removeConstraints();
    void setTransform(const hkQsTransformf& transform);

    void registerSelf();
    void unregisterSelf();

    void updateGravityFactorOverride();

    BoneAccessor* getBoneAccessor() const;

    SkeletonMapper* mSkeletonMapper = nullptr;
    ModelBoneAccessor* mModelBoneAccessor = nullptr;
    hkaRagdollInstance* mRagdollInstance = nullptr;
    SystemGroupHandler* mGroupHandler = nullptr;
    /// The rigid bodies of bones.
    sead::Buffer<RagdollRigidBody*> mBoneRigidBodies;
    /// The ground contacts found for the bones.
    sead::Buffer<BoneContact> mBoneContacts;
    /// The contact state of each bone (0 = disabled, 1 = hit, 2 = adjacent to a hit).
    sead::Buffer<u32> mBoneContactStates;
    hkRootLevelContainer* mRootLevelContainer = nullptr;
    sead::SafeString mName;
    u8* mRagdollData = nullptr;
    u32 mRagdollDataSize = 0;
    hkQsTransformf* mTransform = nullptr;
    /// The weight used to blend each bone between the ragdoll pose and the model pose.
    sead::Buffer<float> mBonePoseWeights;
    float _98 = 0.1;
    float mGravityFactorOverride = 1.0;
    sead::Buffer<hkQsTransformf> mBoneTransforms;
    u32 mBoneTransformsByteSize = 0;
    const RagdollParam* mRagdollParam = nullptr;
    sead::TypedBitFlag<Flag> mFlags;
    sead::BitFlag32 mDisabledConstraints;
    sead::BitFlag32 mKeyframedBones;
    sead::BitFlag32 mKeyframedBonesToSyncTo;
    gsys::Model* mModel = nullptr;
    RigidBody* mExtraRigidBody = nullptr;
    /// Used instead of the first bone's rigid body when the ground contacts are scanned.
    RigidBody* mGroundContactBody = nullptr;
    /// How many frames contacts must stay disabled after being added to the world.
    u8 mContactNoneTimer;
    u8 mContactNoneDuration;
    /// Number of valid entries in mBoneContacts.
    u8 mNumBoneContacts = 0;
    u8 mBoneIndexForExtraRigidBody = 0;
    ContactLayer mContactLayer = ContactLayer::EntityRagdoll;
};
KSYS_CHECK_SIZE_NX150(RagdollInstance, 0xf0);

}  // namespace ksys::phys
