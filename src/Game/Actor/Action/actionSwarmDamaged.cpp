#include "Game/Actor/Action/actionSwarmDamaged.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"

namespace uking::action {

SwarmDamaged::SwarmDamaged(const InitArg& arg) : SwarmDamagedBase(arg) {}

SwarmDamaged::~SwarmDamaged() = default;

bool SwarmDamaged::init_(sead::Heap* heap) {
    return SwarmDamagedBase::init_(heap);
}

void SwarmDamaged::enter_(ksys::act::ai::InlineParamPack* params) {
    SwarmDamagedBase::enter_(params);
    if (isFinished() || isFailed())
        return;

    auto* swarm = static_cast<act::Swarm*>(mActor);
    createSwarmDropActors(swarm);
    sead::Vector3f damage_dir;
    s32 count = 0;
    act::getSwarmDamageDirAndCount(swarm, &damage_dir, &count);
    for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit)
            continue;

        auto pos = unit->mPatternPos;
        pos.x *= 5.0f;
        pos.x += pos.x >= 0.0f ? 0.5f : -0.5f;
        if (count != 0)
            pos.x = alignOffsetWithDamage(pos.x, damage_dir.x);

        if (count == 0 || damage_dir.y > -0.1f) {
            const f32 rate = sead::Mathf::clamp((pos.y + 2.0f) * 0.25f, 0.0f, 1.0f);
            const f32 rise = rate + rate;
            pos.y += rise;
            pos.x += 2.0f - rise;
        }
        unit->mNoisedPos = pos;
    }
}

void SwarmDamaged::createSwarmDropActors(act::Swarm* swarm) {
    auto* damage_mgr = act::getDamageMgrDerived(swarm);
    if (!damage_mgr || damage_mgr->getDamageType() == -1)
        return;

    sead::Vector3f pos, dir;
    calcDropSpawnPosAndDir(damage_mgr, &pos, &dir);
    for (s32 i = 0; i < *mDeadSubActorMax_s; ++i) {
        if (auto* unit = act::findNearestSwarmUnitToPos(swarm, pos))
            requestCreateDropActor(unit, -1);
        pos += dir;
    }
}

void SwarmDamaged::calcDropSpawnPosAndDir(act::DamageManagerBase* damage_mgr, sead::Vector3f* pos,
                                          sead::Vector3f* dir) {
    damage_mgr->getPosition(pos);
    ai::getDamageImpactDir(dir, mActor, damage_mgr);
}

void SwarmDamaged::leave_() {
    SwarmDamagedBase::leave_();
}

void SwarmDamaged::loadParams_() {
    SwarmDamagedBase::loadParams_();
    getStaticParam(&mDeadSubActorMax_s, "DeadSubActorMax");
}

void SwarmDamaged::calc_() {
    SwarmDamagedBase::calc_();
}

}  // namespace uking::action
