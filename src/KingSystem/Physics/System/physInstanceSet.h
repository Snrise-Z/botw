#pragma once

#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
#include <container/seadTList.h>
#include <hostio/seadHostIONode.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyParam.h"

namespace gsys {
class Model;
}

namespace sead {
class DirectResource;
}

namespace ksys::res {
class Handle;
class RagdollBlendWeight;
class RagdollConfigList;
}  // namespace ksys::res

namespace ksys::phys {

class CharacterController;
class CharacterFormSet;
class ClothSet;
class CollisionInfo;
class ContactPointInfo;
class ModelBoneAccessor;
class NavMeshCharacter;
class ParamSet;
class RagdollInstance;
class RigidBodySet;
class SupportBoneWork;
class SystemGroupHandler;
class UserTag;

class InstanceSet : public sead::hostio::Node {
public:
    enum class Flag : u32 {
        /// The instance's physics is active; all transform updates are gated on this flag.
        Active = 1 << 0,
        /// The actor's transform was changed and the instance's bodies must be re-synced to it.
        MtxDirty = 1 << 1,
        /// Set once the transform has been applied by setMtxAndScale.
        MtxApplied = 1 << 3,
        DisableDraw = 1 << 2,
        /// The actor is a MapConst actor (either active or passive).
        MapConst = 1 << 7,
        MapConstPassive = 1 << 8,
        MapConstActive = 1 << 9,
        /// The actor name contains "Viewer_ConstPassive".
        ViewerConstPassive = 1 << 10,
        /// Set by the "Lifted" AI when the actor stops being carried; the AI clears it again
        /// on the next calc or when it leaves.
        ReleasedFromCarried = 1 << 11,
        /// Set by ForkAlwaysSetModelEffect to make the actor use its model effect.
        ModelEffect = 1 << 17,
        _200000 = 1 << 21,
        Cloth1 = 1 << 22,
        Cloth2 = 1 << 23,
        Cloth3 = 1 << 24,
        InDemo = 1 << 25,
        /// Set while impulses are disabled on the instance's ragdoll rigid bodies.
        RagdollImpulsesDisabled = 1u << 30,
        /// A full re-derivation of the instance's transforms was requested.
        ResetTransform = 1u << 31,
    };

    InstanceSet(const sead::SafeString& actor_name, const sead::SafeString& actor_profile,
                const ParamSet& param_set);
    virtual ~InstanceSet();

    const sead::SafeString& getName() const { return mName; }
    sead::PtrArray<RigidBodySet>& getRigidBodySets() { return mRigidBodySets; }
    const sead::PtrArray<RigidBodySet>& getRigidBodySets() const { return mRigidBodySets; }
    const ParamSet* getParamSet() const { return mParamSet; }
    CharacterController* getCharacterController() const { return mCharacterController; }
    /// Looks up a character controller form in the instance's parameters (0x7100fbe7f0).
    int findFormIdx(const sead::SafeString& form_type) const;
    ClothSet* getClothSet() const { return mClothSet; }
    /// The instance's ragdoll, or nullptr if it has no ragdoll.
    RagdollInstance* getRagdollInstance() const { return mRagdollInstance; }

    void setMtxDirty();
    /// Sets Flag::DisableDraw if the instance has a cloth set.
    void disableDrawIfClothSet();
    void setInDemo();
    void resetInDemo();
    /// Marks the instance as released from being carried.
    void setReleasedFromCarried() { mFlags.set(Flag::ReleasedFromCarried); }
    /// Clears the "released from being carried" mark.
    void resetReleasedFromCarried() { mFlags.reset(Flag::ReleasedFromCarried); }
    /// Clears the "released from being carried" mark, if it is set.
    bool clearReleasedFromCarried() { return mFlags.testAndClear(Flag::ReleasedFromCarried); }
    /// Disables or restores impulses on the instance's ragdoll rigid bodies.
    /// The body (0x7100fbdd40) has not been decompiled yet; only its signature is known.
    void setRagdollImpulsesDisabled(bool disabled);

    /// Enables the actor's model effect.
    void enableModelEffect() { mFlags.set(Flag::ModelEffect); }
    /// Disables the actor's model effect.
    void disableModelEffect() { mFlags.reset(Flag::ModelEffect); }
    /// Sets the cloth visibility setting, encoded in the Cloth1, Cloth2 and Cloth3 flags.
    /// See getClothVisibilitySetting for the meaning of @a setting.
    void setClothVisibilitySetting(s32 setting);
    /// Copies the cloth visibility setting of @a other to this instance.
    void copyClothVisibilitySetting(InstanceSet* other);
    /// Enables or disables the cloth's wind simulation.
    /// The body (0x7100fbd3ec) has not been decompiled yet; only its signature is known.
    void setClothWindEnabled(bool enabled);
    /// Sets the velocity of the wind acting on the cloth to @a velocity.
    /// The body (0x7100fbd410) has not been decompiled yet; only its signature is known.
    void setClothWindVelocity(const sead::Vector3f& velocity);
    /// Updates the cloth's wind flags: @a enabled turns the wind on and @a reset selects the
    /// second wind state.
    /// The body (0x7100fbd324) has not been decompiled yet; only its signature is known.
    void setClothWindFlags(bool enabled, bool reset);
    /// Returns the cloth visibility setting, encoded in the Cloth1, Cloth2 and Cloth3 flags:
    /// -2 if Cloth1 is set, -1 if Cloth2 is set, 0 if Cloth3 is set and 1 otherwise.
    s32 getClothVisibilitySetting() const;
    /// Adds every rigid body set and rigid body of the instance to the physics world.
    void addToWorld();
    void enableContactLayer(ContactLayer layer);
    /// Disables @a layer on every rigid body set and, unless it is a sensor layer, on the
    /// ragdoll instance and the character controller.
    void disableContactLayer(ContactLayer layer);
    /// Disables all contact layers on every rigid body set and makes the ragdoll instance and
    /// the character controller ignore all contacts.
    void disableAllContactLayers();
    void resetRigidBodyMotion();
    /// Updates the motion type flags of every rigid body of the instance from the motion type the
    /// bodies are configured with, so the change can be applied later by
    /// triggerScheduledMotionTypeChange().
    void updateMotionTypeRelatedFlags();
    /// Applies the motion type changes scheduled by updateMotionTypeRelatedFlags() to every rigid
    /// body of the instance.
    void triggerScheduledMotionTypeChange();
    /// Removes every rigid body set and rigid body of the instance from the physics world.
    void removeFromWorld();
    void setSystemGroupHandler(SystemGroupHandler* handler);
    SystemGroupHandler* getSystemGroupHandler(u32 layer) const {
        return mSystemGroupHandlers[layer];
    }
    /// Assigns @a handler to all of the instance's rigid bodies.
    void assignSystemGroupHandler(SystemGroupHandler* handler);
    /// Validates that @a handler is a handler of the contact layer type @a layer_type and assigns
    /// it to all of the instance's rigid bodies, its ragdoll and its character controller.
    /// The body (0x7100fbe0a0) has not been decompiled yet; only its signature is known.
    void setAssignedSystemGroupHandler(SystemGroupHandler* handler, u32 layer_type);
    /// Removes the system group handlers created for this instance from the physics system.
    void removeSystemGroupHandlers();
    /// Gives every rigid body set that has no system group handler the specified handler, or the
    /// default handler when @a handler is null. The body (0x7100fc012c) has not been decompiled
    /// yet; only its signature is known.
    void setSystemGroupHandlerForRigidBodySets(SystemGroupHandler* handler = nullptr);
    /// Re-applies the system group handler of every rigid body set.
    /// The body (0x7100fc01b0) has not been decompiled yet; only its signature is known.
    void restoreRigidBodySetSystemGroupHandlers();
    /// Sets whether the instance's rigid body sets, rigid bodies, ragdoll and character controller
    /// use the system time factor.
    /// The body (0x7100fb9db0) has not been decompiled yet; only its signature is known.
    void setUseSystemTimeFactor(bool use);
    SystemGroupHandler* getAssignedSystemGroupHandler(u32 layer) const {
        return mAssignedSystemGroupHandlers[layer];
    }
    /// Returns the rigid body at @a body_idx in the rigid body set at @a body_group_idx, or
    /// nullptr if either index is out of range.
    RigidBody* getRigidBody(s32 body_group_idx, s32 body_idx) const;
    /// Searches the instance's rigid body sets for @a body; if found, restores its parameter.
    /// The body (0x7100fbaf18) has not been decompiled yet; only its signature is known.
    bool resetRigidBodyParam(RigidBody* body);
    /// Applies @a param to @a body (contact layer, handler, ground hit and collision settings).
    void applyRigidBodyParam(RigidBody* body, RigidBodyParam* param);
    void setMtxAndScale(const sead::Matrix34f& mtx, bool remove_from_world, bool reset_velocities,
                        f32 scale);
    /// Sets the transform of the model (if @a update_model_mtx is set) and of every link matrix
    /// rigid body. Bodies are removed from the world first if @a remove_from_world is set, and
    /// their velocities are cleared if @a reset_velocities is set.
    void setMtxForLinkMatrices(const sead::Matrix34f& mtx, bool remove_from_world,
                               bool reset_velocities, bool update_model_mtx);
    /// Returns whether the ragdoll's contact point info has at least one valid contact point.
    bool hasRagdollContactPoints() const;
    RigidBody* findRigidBody(const sead::SafeString& body_group_name,
                             const sead::SafeString& body_name) const;
    RigidBody* findRigidBody(const sead::SafeString& name) const;
    RigidBodySet* findBodyGroupByName(const sead::SafeString& name) const;
    RigidBodySet* findBodyGroupByName(const sead::SafeString& name);
    /// Returns the index of the rigid body set with the given name, or -1 if there is none.
    /// The body (0x7100fbb668) has not been decompiled yet; only its signature is known.
    s32 findBodyGroupIndexByName(const sead::SafeString& name) const;
    /// Returns the rigid body set at @a idx, or nullptr if the index is out of range.
    RigidBodySet* getRigidBodySet(s32 idx) const {
        if (static_cast<u32>(idx) >= static_cast<u32>(mRigidBodySets.size()))
            return nullptr;
        return mRigidBodySets[idx];
    }
    bool initContactInfo(sead::Heap* heap);
    s32 findContactPointInfo(const sead::SafeString& name) const;
    s32 findCollisionInfo(const sead::SafeString& name) const;
    CollisionInfo* getCollisionInfo(s32 idx) const {
        if (idx < 0 || static_cast<u32>(idx) >= static_cast<u32>(mCollisionInfo.size()))
            return nullptr;
        return mCollisionInfo[idx];
    }
    /// Returns the contact point info at @a idx, or nullptr if the index is out of range.
    ContactPointInfo* getContactPointInfo(s32 idx) const {
        if (idx < 0 || static_cast<u32>(idx) >= static_cast<u32>(mContactPointInfo.size()))
            return nullptr;
        return mContactPointInfo[idx];
    }
    /// Adds @a node to the list of the instance's extra rigid bodies.
    void addRigidBodyNode(sead::TListNode<RigidBody*>* node) { mList.pushBack(node); }
    /// Unlinks and destroys an extra rigid body and its node, if present (0x7100fc0600).
    void destroyExtraRigidBody(RigidBody* body);

    /// Re-applies the configured parameter of every rigid body of the instance to the body
    /// itself (contact layer, masks and collision settings).
    void applyRigidBodyParams();

    /// Updates the instance's rigid bodies from the actor's model matrix.
    void updateMtx(const sead::Matrix34f& mtx);
    /// Sets the transform of every link matrix's rigid body that is a sensor if @a is_sensor is
    /// set and an entity otherwise. Bodies that are in the world are moved by changing their
    /// velocity instead of their transform unless @a force_set_transform is set.
    void setLinkMatrixTransforms(const sead::Matrix34f& mtx, bool is_sensor,
                                 bool force_set_transform);
    /// Returns the index of the ragdoll blend weight state called @a name; the two built-in
    /// states ("full_key_framed" and "full_dynamic") come first, before the resource's states.
    s32 findRagdollBlendWeightStateIdx(const sead::SafeString& name) const;
    /// Activates the ragdoll blend weight state at @a idx, resetting its controller.
    /// The body (0x7100fbc838) has not been decompiled yet; only its signature is known.
    void setRagdollBlendWeightState(s32 idx);
    /// Sets the blend factor of the ragdoll blend weight state at @a idx.
    /// The body (0x7100fbdb90) has not been decompiled yet; only its signature is known.
    void setRagdollBlendWeightFactor(s32 idx, f32 factor);
    /// Index of the ragdoll blend weight state that is currently active.
    s8 getRagdollBlendWeightStateIdx() const { return mRagdollBlendWeightStateIdx; }

private:
    /// Describes a rigid body whose transform is driven by a bone of the actor's model.
    struct LinkMatrix {
        u8 _0[0x30];               // 0x00
        s16 mModelUnitIndex;       // 0x30
        s16 mBoneIndex;            // 0x32
        u8 _34[0x4];               // 0x34
        RigidBody* mRigidBody;     // 0x38
        u8 _40[0x4];               // 0x40
        bool mAlwaysSetTransform;  // 0x44
        bool mSkipTransform;       // 0x45
        u8 _46[0x2];               // 0x46
    };
    KSYS_CHECK_SIZE_NX150(LinkMatrix, 0x48);

    sead::SafeString mName;
    const ParamSet* mParamSet;
    sead::TypedBitFlag<Flag> mFlags;
    u16 _24{};
    u16 _26{};
    gsys::Model* mModel{};
    f32 mScale = 1.0f;
    UserTag* mUserTag{};
    sead::PtrArray<RigidBodySet> mRigidBodySets;
    sead::PtrArray<CollisionInfo> mCollisionInfo;
    sead::PtrArray<ContactPointInfo> mContactPointInfo;
    sead::Buffer<res::Handle*> mRigidBodySetResHandles;

    CharacterController* mCharacterController{};
    CharacterFormSet* mCharacterFormSet{};

    RagdollInstance* mRagdollInstance{};
    sead::Buffer<void*> _98;
    ContactPointInfo* mRagdollContactPointInfo{};
    res::Handle* mRagdollResHandle{};
    res::RagdollBlendWeight* mRagdollBlendWt{};
    res::RagdollConfigList* mRagdollConfigList{};

    res::Handle* mClothResHandle{};
    sead::DirectResource* mClothRes{};
    ClothSet* mClothSet{};

    res::Handle* mSupportBoneResHandle{};
    SupportBoneWork* mSupportBoneWork{};      // 0xe8
    ModelBoneAccessor* mModelBoneAccessor{};  // 0xf0

    NavMeshCharacter* mNavMeshCharacter{};
    sead::Buffer<void*> _100;
    u16 _110{};
    s8 mRagdollBlendWeightStateIdx{-1};
    sead::ObjArray<LinkMatrix> mLinkMatrices;
    sead::Buffer<void*> _138;
    sead::TList<RigidBody*> mList;
    sead::ListImpl _160;
    /// System group handlers created for this instance (Entity and Sensor).
    SystemGroupHandler* mSystemGroupHandlers[2];
    /// Handlers currently assigned to the instance's rigid bodies; may differ from the ones
    /// created above when the actor swaps in a shared handler.
    SystemGroupHandler* mAssignedSystemGroupHandlers[2];
};
KSYS_CHECK_SIZE_NX150(InstanceSet, 0x198);

}  // namespace ksys::phys
