#include "Game/Actor/Action/actionSwarmAreaDamaged.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actChemical.h"

namespace uking::action {

SwarmAreaDamaged::SwarmAreaDamaged(const InitArg& arg) : SwarmDamagedBase(arg) {}

SwarmAreaDamaged::~SwarmAreaDamaged() = default;

bool SwarmAreaDamaged::init_(sead::Heap* heap) {
    return SwarmDamagedBase::init_(heap);
}

inline void SwarmAreaDamaged::createDropsNearSource(act::Swarm* swarm,
                                                    const sead::Vector3f& source_pos) {
    const s32 max_drops = *mDeadSubActorMax_s;
    for (s32 i = 0; i < max_drops; ++i) {
        act::SwarmUnitBase* closest = nullptr;
        f32 min_dist_sq = sead::Mathf::infinity();
        const s32 num_units = swarm->mUnits.size();
        for (s32 j = 0; j < num_units; ++j) {
            auto* unit = swarm->mUnits[j];
            if (!unit || unit->isReleased() || isUnitPendingDropCreation(unit))
                continue;

            const f32 dist_sq = (source_pos - unit->mLocalMtx.getTranslation()).squaredLength();
            if (dist_sq < min_dist_sq) {
                closest = unit;
                min_dist_sq = dist_sq;
            }
        }
        if (!closest || (closest->mLocalMtx.getTranslation() - source_pos).squaredLength() >
                            sead::Mathf::square(5.0f))
            break;
        requestCreateDropActor(closest, -1);
    }
}

static void dampSwarmVelocity(ksys::act::Actor* actor) {
    if (auto* controller = actor->getCharacterController())
        act::dampCharacterControllerVelocityExceptAlongDir(controller, -sead::Vector3f::ey, 0.2f);
}

// NON_MATCHING: The compiler keeps the unit buffer address live across both loops and uses a
// conditional select instead of a branch when aligning the X offset with the damage direction.
void SwarmAreaDamaged::enter_(ksys::act::ai::InlineParamPack* params) {
    SwarmDamagedBase::enter_(params);
    if (isFinished() || isFailed())
        return;

    auto* swarm = static_cast<act::Swarm*>(mActor);
    if (auto* damage_mgr = act::getDamageMgrDerived(swarm)) {
        auto* source_link = damage_mgr->getDamageSourceProcLink();
        ksys::act::ActorLinkConstDataAccess source;
        ksys::act::acquireActor(source_link, &source);
        sead::Vector3f source_pos;
        source.getActorMtx().getTranslation(source_pos);
        createDropsNearSource(swarm, source_pos);

        sead::Vector3f damage_dir;
        s32 count = 0;
        act::getSwarmDamageDirAndCount(swarm, &damage_dir, &count);
        auto local_source = source_pos;
        local_source.mul(swarm->mInverseMtx);
        for (s32 i = 0; i < swarm->mUnits.size(); ++i) {
            auto* unit = swarm->mUnits[i];
            if (!unit)
                continue;

            sead::Vector3f unit_pos;
            unit->getLocalPos(&unit_pos);
            auto dir = unit_pos - local_source;
            const f32 dist = dir.normalize();
            auto pos = unit->mPatternPos;
            if (dist < 7.5f) {
                pos += dir * 7.5f;
            } else if (dist < 15.0f) {
                pos += dir * (15.0f - dist + sead::GlobalRandom::instance()->getF32() * 0.5f);
            }
            if (count != 0) {
                pos.x = alignOffsetWithDamage(pos.x, damage_dir.x);
                pos.y = alignOffsetWithDamage(pos.y, damage_dir.y);
            }
            unit->mNoisedPos = pos;
        }
    }
    if (auto* chemical = swarm->getChemicalStuff())
        chemical->mLightningStrikeTimer = 0.0f;
    dampSwarmVelocity(swarm);
}

void SwarmAreaDamaged::calc_() {
    SwarmDamagedBase::calc_();
    dampSwarmVelocity(mActor);
}

void SwarmAreaDamaged::leave_() {
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->mLightningStrikeTimer = 1.0f;
    SwarmDamagedBase::leave_();
}

void SwarmAreaDamaged::loadParams_() {
    SwarmDamagedBase::loadParams_();
    getStaticParam(&mDeadSubActorMax_s, "DeadSubActorMax");
}

void SwarmAreaDamaged::updateSwarmMembersMove(act::Swarm* swarm) {
    act::updateSwarmMembersMoveNoised(swarm, nullptr, nullptr, nullptr, false, *mSpeed_s);
    act::rotateSwarmUnitsUpToVelocity(swarm, sead::Vector3f::ey);
}

}  // namespace uking::action
