#include "Game/Actor/AI/behaviorGiantGuardWeakPoint.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Camera/actCameraUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actGiantEnemy.h"
#include "Game/Actor/actGiantPartBoneUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::behavior {

// NON_MATCHING: only codegen differs. The original holds the owning actor and the newly created
// GiantPartBoneUnit in two callee-saved registers in the opposite order from this build, and it
// schedules two independent vtable-table loads in a different order. All values and the control
// flow are identical.
bool getOrCreateGiantPartBoneUnit(void** out, sead::Heap* heap, void* cell,
                                  ksys::act::Actor* actor) {
    *out = nullptr;
    if (!cell)
        return false;

    auto** unit_cell = static_cast<GiantPartBoneUnit**>(cell);
    auto* unit = *unit_cell;

    if (!unit) {
        unit = new (heap) GiantPartBoneUnit(actor);
        if (!unit)
            return false;

        unit->mRefCount = 1;
        *unit_cell = unit;
    } else {
        if (!sead::IsDerivedFrom<GiantPartBoneUnit>(unit))
            return false;

        ++unit->mRefCount;
    }

    *out = cell;
    return true;
}

GiantGuardWeakPoint::GiantGuardWeakPoint(const InitArg& arg) : Behavior(arg), mPart(mActor) {}

bool GiantGuardWeakPoint::isPlayerCameraAimingAtActor() const {
    auto* actor = mActor;
    if (!actor)
        return false;

    const s32 state = ai::getEnemyTargetStateMaybe(actor);
    if (state != 5 && state != 2)
        return false;

    auto* target = ai::getEnemyTargetLink(actor);
    if (!target || !ksys::act::isPlayerProfile(target))
        return false;

    bool has_bow;
    {
        ksys::act::ActorLinkConstDataAccess player;
        act::PlayerInfo::getPlayerMaybe(&player);
        has_bow = act::PlayerBase::isBowEquipmentTypeMaybe(player);
    }
    if (!has_bow) {
        ksys::act::ActorLinkConstDataAccess player;
        act::PlayerInfo::getPlayerMaybe(&player);
        if (!act::PlayerBase::isAiming(player))
            return false;
    }

    sead::Vector3f camera_pos, camera_dir;
    if (!cam::getCameraPositionMaybe(&camera_pos) || !cam::getCameraLookVectorMaybe(&camera_dir))
        return false;

    actor = mActor;
    auto pos = actor->getMtx().getTranslation();
    if (*mWeakPointArmorIdx >= 0) {
        if (auto* giant = sead::DynamicCast<act::GiantEnemy>(actor)) {
            const s32 idx = *mWeakPointArmorIdx;
            if (u32(idx) < 4) {
                auto* proc = giant->getArmorLinks().mLinks[idx].getProc(nullptr, nullptr);
                if (auto* armor = sead::DynamicCast<ksys::act::Actor>(proc))
                    pos = armor->getMtx().getTranslation();
            }
        }
    }

    auto dir = pos;
    dir -= camera_pos;
    dir.normalize();
    return dir.dot(camera_dir) >= sead::Mathf::cos(*mGuardAngleRange);
}

void GiantGuardWeakPoint::loadParams() {
    getS32(&mTargetBone, "TargetBone");
    getS32(&mDelayTime, "DelayTime");
    getS32(&mWeakPointArmorIdx, "WeakPointArmorIdx");
    getF32(&mGuardAngleRange, "GuardAngleRange");
    getF32(&mRestLifeRate, "RestLifeRate");
    getString(&mGuardStartAS, "GuardStartAS");
    getString(&mGuardLoopAS, "GuardLoopAS");
    getString(&mGuardEndAS, "GuardEndAS");
    getString(&mGuardTgName, "GuardTgName");
    getString(&mPartialBoneName, "PartialBoneName");
    getAITreeVariable(&mGiantPartBoneUnitSlot, "GiantPartBoneUnit");
}

}  // namespace uking::behavior
