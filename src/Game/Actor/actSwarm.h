#pragma once

#include <container/seadBuffer.h>
#include <container/seadSafeArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProcHandle;
class InstParamPack;
}  // namespace ksys::act

namespace ksys::as {
class ASList;
}

namespace ksys::phys {
class CollisionInfo;
class SphereRigidBody;
}  // namespace ksys::phys

namespace uking::act {

class SwarmBodyLink;
class SwarmPlacement;
class SwarmUnitBase;

/// A swarm: an enemy whose sub-models are animated as separate units that move around the actor.
class Swarm : public Enemy {
    SEAD_RTTI_OVERRIDE(Swarm, Enemy)
public:
    explicit Swarm(const CreateArg& arg);
    ~Swarm() override;

    static Swarm* construct(const CreateArg& arg, sead::Heap* heap);

    bool hasCustomBoundingSphere() override { return true; }
    void getBoundingSphere(sead::Vector3f* out_center, f32* out_radius) override;
    s32 getSubModelNum() override { return mUnits.size(); }
    gsys::Model* getSubModel(s32 index) override;
    void onVelocityControlChanged(bool enabled) override;
    void onModelOpacityApplied(f32 opacity) override;
    InitResult init_() override;
    DamageStatus* createDamageStatus(sead::Heap* heap) override;
    void enterCalcSetup() override;
    void startModelAnimation() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void updateAS(bool skip_physics_update, bool update_model) override;
    void postCalc() override;
    bool startPreparingForPreDelete_() override;
    void preDelete2_(const PreDeleteArg& arg) override;
    void setMtx(const sead::Matrix34f& mtx, bool warp, bool update_cloth) override;
    void destroyModels() override;
    bool handleActorMessage(const ksys::Message* message) override;

    /// Hook called by AddSwarmMove::enter_ with the AI's material animation @a name; it has no
    /// effect in release builds. The name is inferred from that call site and its argument.
    void setMaterialAnim(const sead::SafeString& name);

    bool isCollisionSlotColliding(s32 index) const;

    /// Only the target bodies bound to units are affected, not the four collision spheres.
    static void removeTargetBodiesFromWorld(ksys::act::Actor* actor);
    static void addTargetBodiesToWorld(ksys::act::Actor* actor);

    /// Marks a unit as released and decrements the active count on its first release.
    void releaseUnit(SwarmUnitBase* unit);

    /// Returns the index of the given member of an animation group, or -1 past its end.
    s32 getUnitIndexForASList(s32 group, s32 member) const {
        const s32 index = member * mASLists.size() + group;
        return index < mUnits.size() ? index : -1;
    }

    /// The swarm units; each unit drives one of the actor's sub-models.
    /* 0x14c8 */ sead::Buffer<SwarmUnitBase*> mUnits;

    /// Units with the same index modulo four share an animation sequence.
    /* 0x14d8 */ sead::SafeArray<ksys::as::ASList*, 4> mASLists;

private:
    void blendPosesIntoModels();

    struct CollisionSlot {
        sead::Vector3f initialPos;
        sead::Vector3f localPos;
        ksys::phys::SphereRigidBody* body{};
        Swarm* swarm{};
        ksys::phys::CollisionInfo* collisionInfo{};
    };
    friend void updateSwarmCollisionSlotBody(CollisionSlot* slot, bool stop);
    /// Spheres covering the four quadrants of the swarm, independent of the individual units.
    /* 0x14f8 */ sead::SafeArray<CollisionSlot, 4> mCollisionSlots;

public:
    /// Cached by setMtx to convert world positions into the swarm's formation space.
    /* 0x15b8 */ sead::Matrix34f mInverseMtx;
    /* 0x15e8 */ sead::Buffer<SwarmBodyLink> mAttackBodies;
    /* 0x15f8 */ sead::Buffer<SwarmBodyLink> mTargetBodies;
    /* 0x1608 */ SwarmPlacement* mPlacement{};
    /// Starts at mUnits.size() and decreases once for each unit released from the swarm.
    /* 0x1610 */ s32 mNumActiveUnits{};
    /// Whether the swarm is currently affected by the Stasis rune; set when the stasis message
    /// arrives and cleared at the start of every calc.
    /* 0x1614 */ bool mIsStasised{};

    struct MoveController {
        Swarm* swarm;
        f32 speed = 0.1f;
        f32 noise = 0.1f;
        s32 moveMode{};
        s32 rotationMode{};
    };
    /* 0x1618 */ MoveController mMoveController{this};

private:
    /// Material user data installed on each sub-model at the start of calc.
    struct UnitModelData {
        Swarm* swarm;
        s32 unitIndex;
    };
    /* 0x1630 */ sead::Buffer<UnitModelData> mUnitModelData;
};
KSYS_CHECK_SIZE_NX150(Swarm, 0x1640);

/// Returns the rounded damage rate of the corresponding attack in the actor's damage params.
/// For a bee swarm this is the number of units to release at the point of impact.
s32 getDamageRateForAttackType(ksys::act::Actor* actor, s32 reaction_type);

/// Finds the closest unit that has not yet been released from the swarm.
SwarmUnitBase* findNearestSwarmUnitToPos(Swarm* swarm, const sead::Vector3f& pos);

/// Requests the actor configured for a dead swarm unit, if one is specified.
void requestCreateSwarmDeadActor(ksys::act::Actor* actor, ksys::act::BaseProcHandle* handle,
                                 ksys::act::InstParamPack* params);

void setSwarmDropTableParam(ksys::act::Actor* actor);

bool isAnySwarmCollisionSlotColliding(Swarm* swarm);
s32 countSwarmCollidingSlots(Swarm* swarm);
void getSwarmDamageDirAndCount(Swarm* swarm, sead::Vector3f* dir, s32* count);

/// Like the default move, but follows each unit's displaced target during a damage reaction.
bool updateSwarmMembersMoveNoised(ksys::act::Actor* actor, sead::Vector3f* out_move_vec,
                                  const sead::Vector3f* cur_move_vec, s32* out_num_collisions,
                                  bool skip_apply, f32 speed);

/// Moves the swarm units of @a actor around it, using the swarm's default unit pattern.
/// @param out_move_vec       Receives the move vector the swarm units follow.
/// @param cur_move_vec       The move vector the swarm units are currently following.
/// @param out_num_collisions Receives how many of the swarm's collision slots are blocking it.
/// @param skip_apply         When set, the new unit transforms are not written back to the units.
/// @param speed              The speed at which the units move.
/// @returns whether the swarm still has a valid move.
bool updateSwarmMembersMoveDefaultMaybe(ksys::act::Actor* actor, sead::Vector3f* out_move_vec,
                                        const sead::Vector3f* cur_move_vec, s32* out_num_collisions,
                                        bool skip_apply, f32 speed);

/// Rotates the models of all of @a actor's swarm units towards the velocity they are moving in,
/// using @a up as the up direction of the rotation.
void rotateSwarmUnitsUpToVelocity(ksys::act::Actor* actor, const sead::Vector3f& up);

/// Rotates the models of all of @a actor's swarm units towards the direction they are facing,
/// using @a up as the up direction of the rotation.
void rotateSwarmUnitsFrontToVelocity(ksys::act::Actor* actor, const sead::Vector3f& up);

/// Sets a randomly picked acc rate in [@a min, @a max) on every swarm unit of @a actor.
void setSwarmUnitsRandomAccRate(ksys::act::Actor* actor, f32 min, f32 max);

/// Plays the material animation @a name at @a frame on all of @a actor's swarm units.
void setAllSwarmUnitsMaterialAnim(ksys::act::Actor* actor, f32 frame, const sead::SafeString& name);

/// Plays the animation @a name on every model actor of the swarm. The animation slot and the
/// sequence bank select the AS sequence to start.
void setSwarmASByName(ksys::act::Actor* actor, const sead::SafeString& name, bool is_ignore_same,
                      bool is_set_frame, s32 slot, s32 seq_bank);

/// Like setSwarmASByName, but does nothing if @a actor is not a swarm.
void setSwarmASByNameChecked(ksys::act::Actor* actor, const sead::SafeString& name,
                             bool is_ignore_same, bool is_set_frame, s32 slot, s32 seq_bank);

}  // namespace uking::act
