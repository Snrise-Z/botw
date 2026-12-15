#pragma once

#include <container/seadBuffer.h>
#include <container/seadListImpl.h>
#include <container/seadObjArray.h>
#include <container/seadPtrArray.h>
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
class ClothResource;
class ClothSet;
class CollisionInfo;
class ContactPointInfo;
class ModelBoneAccessor;
class NavMeshCharacter;
class ParamSet;
class RagdollController;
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
        /// Set by ForkAlwaysSetModelEffect to make the actor use its model effect.
        ModelEffect = 1 << 17,
        _200000 = 1 << 21,
        Cloth1 = 1 << 22,
        Cloth2 = 1 << 23,
        Cloth3 = 1 << 24,
        InDemo = 1 << 25,
        /// A full re-derivation of the instance's transforms was requested.
        ResetTransform = 1u << 31,
    };

    enum class Flag2 : u32 {
        /// Map-const passive actors are only initialised when this flag is set.
        AllowMapConstPassive = 1 << 20,
    };

    InstanceSet(const sead::SafeString& actor_name, const sead::SafeString& actor_profile,
                const ParamSet& param_set);
    virtual ~InstanceSet();

    const sead::SafeString& getName() const { return mName; }
    sead::PtrArray<RigidBodySet>& getRigidBodySets() { return mRigidBodySets; }
    const sead::PtrArray<RigidBodySet>& getRigidBodySets() const { return mRigidBodySets; }
    const ParamSet* getParamSet() const { return mParamSet; }
    CharacterController* getCharacterController() const { return mCharacterController; }
    ClothSet* getClothSet() const { return mClothSet; }

    void setMtxDirty();
    void clothVisibleStuff();
    void setInDemo();
    void resetInDemo();
    /// Enables the actor's model effect.
    void enableModelEffect() { mFlags.set(Flag::ModelEffect); }
    void clothVisibleStuff_0(s32 setting);
    void sub_7100FB9BAC(InstanceSet* other);
    u32 sub_7100FB9C2C() const;
    void sub_7100FBA9BC();
    void enableContactLayer(ContactLayer layer);
    void sub_7100FBACE0(ContactLayer layer);
    void sub_7100FBAD74();
    void resetRigidBodyMotion();
    /// Removes every rigid body set and rigid body of the instance from the physics world.
    void removeFromWorld();
    void setSystemGroupHandler(SystemGroupHandler* handler);
    SystemGroupHandler* getSystemGroupHandler(u32 layer) const {
        return mSystemGroupHandlers[layer];
    }
    /// Assigns @a handler to all of the instance's rigid bodies.
    void assignSystemGroupHandler(SystemGroupHandler* handler);
    /// Removes the system group handlers created for this instance from the physics system.
    void removeSystemGroupHandlers();
    SystemGroupHandler* getAssignedSystemGroupHandler(u32 layer) const {
        return mAssignedSystemGroupHandlers[layer];
    }
    void* sub_7100FBAEDC(s32 rigidbody_idx, s32 ragdoll_idx) const;
    /// Searches the instance's rigid body sets for @a body; if found, updates its parameter.
    /// The body (0x7100fbaf18) has not been decompiled yet; only its signature is known.
    bool sub_7100FBAF18(RigidBody* body);
    void sub_7100FBB00C(RigidBody* body, RigidBodyParam* param);
    void setMtxAndScale(const sead::Matrix34f& mtx, bool a2, bool a3, f32 scale);
    void setMtx_x(const sead::Matrix34f& mtx, bool a2, bool a3, bool a4);
    void sub_7100FBB4B4();
    /// Initialises the instance's physics from @a user_tag and its parameters.
    bool init(UserTag* user_tag, res::RagdollBlendWeight* ragdoll_blend_weight,
              res::RagdollConfigList* ragdoll_config_list, sead::Heap* heap, sead::Heap* heap2,
              sead::DirectResource* res, bool a7);
    /// Creates or replaces the instance's model and rebuilds the physics attached to it.
    bool setModel(gsys::Model* model, sead::Heap* heap, f32 scale);
    void* findX(const sead::SafeString& a1, const sead::SafeString& a2) const;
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
    void sub_7100FBD284(const sead::Matrix34f& mtx);
    void sub_7100FBC890(const sead::Matrix34f& mtx, bool a2, bool a3);
    s32 sub_7100FBDA2C(const sead::SafeString& name) const;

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
    sead::TypedBitFlag<Flag2> mFlags2;  // 0x24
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
    sead::Buffer<RagdollController*> mRagdollControllers;  // 0x98
    ContactPointInfo* mRagdollContactPointInfo{};
    res::Handle* mRagdollResHandle{};
    res::RagdollBlendWeight* mRagdollBlendWt{};
    res::RagdollConfigList* mRagdollConfigList{};

    res::Handle* mClothResHandle{};
    ClothResource* mClothResource{};
    ClothSet* mClothSet{};

    res::Handle* mSupportBoneResHandle{};
    SupportBoneWork* mSupportBoneWork{};      // 0xe8
    ModelBoneAccessor* mModelBoneAccessor{};  // 0xf0

    NavMeshCharacter* mNavMeshCharacter{};
    sead::Buffer<void*> _100;
    u16 _110{};
    u8 _112{0xff};
    sead::ObjArray<LinkMatrix> mLinkMatricesMaybe;
    sead::Buffer<void*> _138;
    sead::TList<RigidBody*> mList;
    sead::ListImpl _160;
    /// System group handlers created for this instance (Entity and Sensor).
    SystemGroupHandler* mSystemGroupHandlers[2];
    /// Handlers currently assigned to the instance's rigid bodies; may differ from the ones
    /// created above when the actor swaps in a shared handler.
    SystemGroupHandler* mAssignedSystemGroupHandlers[2];

private:
    void initRigidBodies(sead::Heap* heap, sead::Heap* heap2);
    void sub_7100FB8F10(sead::Heap* heap, sead::Heap* heap2);
    void sub_7100FB90C4(sead::Heap* heap);
    void sub_7100FB9378(sead::Heap* heap);
    void sub_7100FB9928(sead::Heap* heap);
    bool sub_7100FBE4E4(sead::Heap* heap, bool a2);
    bool sub_7100FBEC48(sead::Heap* heap);
    bool sub_7100FBF368(sead::Heap* heap, sead::DirectResource* res, sead::Heap* heap2);
    bool sub_7100FBF87C(sead::Heap* heap, sead::DirectResource* res, sead::Heap* heap2);
};
KSYS_CHECK_SIZE_NX150(InstanceSet, 0x198);

}  // namespace ksys::phys
