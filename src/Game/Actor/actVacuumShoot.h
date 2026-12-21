#pragma once

#include <basis/seadTypes.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;

namespace ai {
class ActionBase;
}
}  // namespace ksys::act

namespace uking::act {

/// State used while computing and firing a "vacuum" bullet.
///
/// constructVacuumShootHelper() initialises the state and loadVacuumShootParams() fills the
/// parameter members in. Most of them keep the name of the parameter they are read from; _s marks
/// a static parameter and _d a dynamic one.
class VacuumShoot {
public:
    // 0x00: the AS sequence the shoot event is triggered on; static_param "SeqBank".
    const int* mSeqBank_s{};
    // 0x08: the AS sequence set the shoot event is triggered on; static_param "TargetBone".
    const int* mTargetBone_s{};
    // 0x10: how fast the bullet is launched; static_param "ShootSpeed".
    const float* mShootSpeed_s{};
    // 0x18: static_param "MaxNoiseDist".
    const float* mMaxNoiseDist_s{};
    // 0x20: vertical offset added to the target position; static_param "OffsetHeight".
    const float* mOffsetHeight_s{};
    // 0x28: name of the actor parts the bullet is attached to; static_param "PartsKey".
    sead::SafeString mPartsKey_s{};
    // 0x38: name of the bone the bullet is positioned on; static_param "BaseNode".
    sead::SafeString mBaseNode_s{};
    // 0x48: local offset of the bullet in the base bone's space; static_param "ShootOffset".
    const sead::Vector3f* mShootOffset_s{};
    // 0x50: local rotation of the bullet in the base bone's space; static_param "ShootRotate".
    const sead::Vector3f* mShootRotate_s{};
    // 0x58: local rotation speed of the bullet; static_param "ShootRotSpeed".
    const sead::Vector3f* mShootRotSpeed_s{};
    // 0x60: lower limit of the randomly picked launch direction; static_param "DirMinAngle".
    const sead::Vector3f* mDirMinAngle_s{};
    // 0x68: upper limit of the randomly picked launch direction; static_param "DirMaxAngle".
    const sead::Vector3f* mDirMaxAngle_s{};
    // 0x70: position of the target; dynamic_param "TargetPos".
    sead::Vector3f* mTargetPos_d{};
    // 0x78: velocity of the target; dynamic_param "TargetVel".
    sead::Vector3f* mTargetVel_d{};
    // 0x80: the actor the state is linked to. constructVacuumShootHelper() only stores the actor
    // if it is an enemy, so the shooter's parts actors are read through an enemy cast.
    ksys::act::Actor* mActor{};
    // 0x88: the model unit and bone the base matrix is read from. initVacuumShootHelper()
    // resolves it from mBaseNode_s; the actor's own matrix is used instead while it is invalid.
    gsys::BoneAccessKey mBaseNodeKey{};
    // 0x8c: padding that aligns mActorPartsName.
    u8 _8c[0x4];
    // 0x90: name of the actor parts the bullet is attached to. constructVacuumShootHelper()
    // constructs it in place and enterVacuumShootHelper() copies mPartsKey_s into it;
    // PreductVacuumBurstShoot replaces it with one of its own parameters before each shot.
    sead::SafeString mActorPartsName;
    // 0xa0: whether the bullet actor of a previous shot is reused instead of firing a new one.
    bool mIsReuseBullet;
    // 0xa1: padding that rounds the class size up to its alignment.
    u8 _a1[0x7];

    /// Kept out of line so that the actions that own a VacuumShoot construct it through a single
    /// call; the original member is trivially constructible and so has no construction code in
    /// those actions at all, but a call is closer than inlining the SafeString stores into them.
    VacuumShoot();
    /// Declared out of line so that the actions that own a VacuumShoot emit a call to it, like
    /// the original does; its body is otherwise empty.
    ~VacuumShoot();
};
KSYS_CHECK_SIZE_NX150(VacuumShoot, 0xa8);

/// Initialises @a state and links it to @a actor.
void constructVacuumShootHelper(VacuumShoot* state, ksys::act::Actor* actor);

/// Resolves the state's target bone on the linked actor's model.
bool initVacuumShootHelper(VacuumShoot* state);

/// Reads the vacuum shoot parameters from @a action into @a state.
void loadVacuumShootParams(VacuumShoot* state, ksys::act::ai::ActionBase* action);

/// Starts the vacuum shoot on @a state; returns false if the target actor is missing or asleep.
bool enterVacuumShootHelper(VacuumShoot* state, ksys::act::ai::ActionBase* action);

/// Returns whether the AS event that fires the vacuumed item has been triggered.
bool checkASShootEventTriggered(VacuumShoot* state);

/// Computes the transform and velocity of a vacuum bullet shot at the predicted target position.
void calcVacuumShootWithPrediction(VacuumShoot* state, sead::Matrix34f* mtx,
                                   sead::Vector3f* velocity, sead::Vector3f* angular_velocity,
                                   bool x, const sead::Vector3f* shoot_dir, f32 t);

/// Fires the actor held by the vacuum shoot state at its predicted target.
void shootVacuumedActorAtPredictedTarget(VacuumShoot* state);

/// Fires the parts actor held by @a state at the predicted target position @a target_pos.
/// The body (0x710073f14c) has not been decompiled yet; only its signature is known.
void calcAndShootVacuumPartsActor(VacuumShoot* state, const sead::Vector3f* target_pos);

/// Sets the scale-up time of the bullet held by @a accessor.
void setBulletScaleTime(ksys::act::ActorLinkConstDataAccess* accessor, ksys::act::Actor* actor,
                        f32 time);

/// Sets the range of the bullet held by @a accessor.
void setBulletRange(ksys::act::ActorLinkConstDataAccess* accessor, ksys::act::Actor* actor,
                    f32 range);

/// Sets whether the bullet held by @a accessor has collision with the attack target enabled.
/// The body (0x7100005ac8) has not been decompiled yet; only its signature is known.
void setBulletIsUseAtCollision(ksys::act::ActorLinkConstDataAccess* accessor,
                               bool is_use_at_collision, ksys::act::Actor* actor);

/// Sets the attack attribute of the bullet held by @a accessor.
/// The body (0x7100005ba4) has not been decompiled yet; only its signature is known.
void setBulletAttackAttr(ksys::act::ActorLinkConstDataAccess* accessor, s32 attack_attr,
                         ksys::act::Actor* actor);

/// Sets the attack type of the bullet held by @a accessor.
/// The body (0x7100005c10) has not been decompiled yet; only its signature is known.
void setBulletAttackType(ksys::act::ActorLinkConstDataAccess* accessor, s32 attack_type,
                         ksys::act::Actor* actor);

/// Sets the cut-grass type of the bullet held by @a accessor.
/// The body (0x7100005c7c) has not been decompiled yet; only its signature is known.
void setBulletCutGrassType(ksys::act::ActorLinkConstDataAccess* accessor, s32 cut_grass_type,
                           ksys::act::Actor* actor);

/// Sets the XLink key of the bullet held by @a accessor.
/// The body (0x7100005ce8) has not been decompiled yet; only its signature is known.
void setBulletXLinkKey(ksys::act::ActorLinkConstDataAccess* accessor, const sead::SafeString& key,
                       ksys::act::Actor* actor);

/// Sets the attack power of the bullet held by @a accessor.
void setBulletAttackPower(ksys::act::ActorLinkConstDataAccess* accessor, s32 attack_power,
                          ksys::act::Actor* actor);

/// Sets the attack target of the bullet held by @a accessor.
/// The body (0x7100005e18) has not been decompiled yet; only its signature is known.
void setBulletAttackTarget(ksys::act::ActorLinkConstDataAccess* accessor, s32 at_target,
                           ksys::act::Actor* actor);

/// Sets the attack direction type of the bullet held by @a accessor.
/// The body (0x7100005e84) has not been decompiled yet; only its signature is known.
void setBulletAttackDirType(ksys::act::ActorLinkConstDataAccess* accessor, s32 dir_type,
                            ksys::act::Actor* actor);

/// Casts a ray from @a start to @a end (both offset vertically by @a offset) and writes the hit
/// position to @a hit_position.
bool rayCastSimple(sead::Vector3f* start, sead::Vector3f* end, sead::Vector3f* hit_position,
                   void* x, void* y, f32 offset);

}  // namespace uking::act
