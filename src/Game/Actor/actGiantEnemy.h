#pragma once

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUnitList.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGiantEnemyDamageCallback.h"
#include "Game/Actor/actGiantEnemyIk.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys::phys {
class NavMeshCharacter;
class RigidBody;
}  // namespace ksys::phys

namespace uking::act {

/// The links from a giant to the four giant armour pieces it is wearing. The giant back-pointer
/// is stored first so that the armour functions can reach the giant from the link set.
struct GiantArmorLinks {
    explicit GiantArmorLinks(GiantEnemy* giant) : mGiant(giant) {}

    GiantEnemy* mGiant;                 // 0x00
    ksys::act::BaseProcLink mLinks[4];  // 0x08
};
KSYS_CHECK_SIZE_NX150(GiantArmorLinks, 0x48);

/// A Hinox or a Stone Talus. Only the members and virtuals used by the giant functions are
/// modelled so far.
// NON_MATCHING: the RTTI check helper is referenced by its own symbol rather than the original's
// address; the runtime type check itself is identical.
class GiantEnemy : public Enemy {
    SEAD_RTTI_OVERRIDE(GiantEnemy, Enemy)
public:
    explicit GiantEnemy(const CreateArg& arg);
    ~GiantEnemy() override;

    static GiantEnemy* construct(const CreateArg& arg, sead::Heap* heap);

    InitResult init_() override;
    bool prepareInit_(sead::Heap* heap, ksys::act::BaseProc::PrepareArg& arg) override;
    void preDelete2_(const ksys::act::BaseProc::PreDeleteArg& arg) override;
    void enterCalcSetup() override;
    void onEnterCalcInit() override;
    bool startPreparingForPreDelete_() override;
    void preCalc() override;
    void beforeModelMatrixUpdate() override;
    bool calcBoneControl() override;
    void preCalcBegin(ksys::VFR::ScopedDeltaSetter* setter) override;
    void postCalcEnd() override;
    void onSleepRequested_(ksys::act::BaseProc::SleepWakeReason reason) override;
    void onWakeUpRequested_(ksys::act::BaseProc::SleepWakeReason reason) override;
    void onDeleteRequested_(ksys::act::BaseProc::DeleteReason reason) override;

    DamageStatus* createDamageStatus(sead::Heap* heap) override;
    bool createInitialWeapons() override;
    void deleteAndCreateDropAndEmit(s32 delete_reason) override;

    void forwardEventJoinRequest(void* request) override;
    void updateNavMeshCharacter(ksys::phys::NavMeshCharacter* navmesh) override;
    void getBodyCenterPos(sead::Vector3f* out) override;

    void getCameraAlphaHideShallow(f32* alpha, s32* type) override;
    void getCameraAlphaHideShallowInstant(f32* alpha, s32* type) override;
    void getCameraAlphaHideDeep(f32* alpha, s32* type) override;
    void getCameraAlphaHideDeepInstant(f32* alpha, s32* type) override;

    void* getIkController() override;

    /// Marks the necklace slot @a flag as worn; only has an effect for Hinoxes with a necklace.
    void setNecklaceFlag(s32 flag);

private:
    /// The giant armour pieces the giant is wearing.
    /* 0x14c8 */ GiantArmorLinks mArmorLinks;
    /* 0x1510 */ GiantEnemyDamageCallback mDamageCallback;
    /// Whether the damage reaction should use the callback's material mask.
    /* 0x1550 */ u8 mField_1550{};
    /// The inverse kinematics controller of the giant.
    /* 0x1558 */ GiantEnemyIk* mIk{};
    /// The rigid body whose center of mass is used as the giant's body center.
    /* 0x1560 */ ksys::phys::RigidBody* mBody{};
    /// Set while the IK should not be advanced by calcBoneControl.
    /* 0x1568 */ u8 mField_1568{};
    /// Units that are notified when the giant's calc state changes.
    /* 0x1570 */ ActorUnitList mUnitList;
};
KSYS_CHECK_SIZE_NX150(GiantEnemy, 0x1588);

/// Puts the giant armour pieces linked to @a links to sleep for @a reason.
void sleepGiantArmors(GiantArmorLinks* links, ksys::act::BaseProc::SleepWakeReason reason);
/// Wakes the giant armour pieces linked to @a links for @a reason.
void wakeUpGiantArmors(GiantArmorLinks* links, ksys::act::BaseProc::SleepWakeReason reason);
/// Deletes the giant armour pieces linked to @a links.
void deleteGiantArmors(GiantArmorLinks* links);
/// Forwards an event join request to the giant armour pieces linked to @a links.
void forwardEventJoinRequestToGiantArmors(GiantArmorLinks* links, void* request);
/// Lets the giant armour pieces linked to @a links react to @a giant's movement.
void updateLinkedGiantArmors(GiantArmorLinks* links, GiantEnemy* giant);

}  // namespace uking::act
