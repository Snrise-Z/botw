#pragma once

#include <basis/seadTypes.h>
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
/// The state is filled in by constructVacuumShootHelper().
class VacuumShoot {
public:
    // 0x00: scratch space used by the vacuum shoot helpers.
    u8 _0[0x90];
    // 0x90: name of the actor parts the bullet is attached to. constructVacuumShootHelper()
    // constructs it in place.
    sead::SafeString mActorPartsName;
    // 0xa0
    bool mIsReuseBullet;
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

/// Sets the attack power of the bullet held by @a accessor.
void setBulletAttackPower(ksys::act::ActorLinkConstDataAccess* accessor, s32 attack_power,
                          ksys::act::Actor* actor);

/// Casts a ray from @a start to @a end (both offset vertically by @a offset) and writes the hit
/// position to @a hit_position.
bool rayCastSimple(sead::Vector3f* start, sead::Vector3f* end, sead::Vector3f* hit_position,
                   void* x, void* y, f32 offset);

}  // namespace uking::act
