#include "Game/Actor/Action/actionPreductVacuumBurstShoot.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actVacuumShoot.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

PreductVacuumBurstShoot::PreductVacuumBurstShoot(const InitArg& arg)
    : HoverPredictVacuumShoot(arg) {}

// NON_MATCHING: the complete-object destructor stores the derived vtable pointer before calling the
// base destructor; the compiler elides that store as dead, turning the destructor into a tail call
// to the base class's destructor. The behaviour is identical, only the code size differs.
PreductVacuumBurstShoot::~PreductVacuumBurstShoot() = default;

bool PreductVacuumBurstShoot::init_(sead::Heap* heap) {
    return HoverPredictVacuumShoot::init_(heap);
}

void PreductVacuumBurstShoot::enter_(ksys::act::ai::InlineParamPack* params) {
    mPartsIndex = 0;
    if (uking::act::getEnemyPartsActorLink(mActor, mPartsKey3_s).hasProc())
        mPartsCount = 3;
    else
        mPartsCount = uking::act::getEnemyPartsActorLink(mActor, mPartsKey2_s).hasProc() ? 2 : 1;

    HoverPredictVacuumShoot::enter_(params);
}

// NON_MATCHING: the compiler merges the two identical SafeString assignments into one, sharing a
// single temporary and selecting the source with a conditional move, and schedules the parts actor
// name stores differently. Every computed value and branch is identical.
void PreductVacuumBurstShoot::shootVacuumedParts(const sead::Vector3f& target_pos) {
    if (mPartsIndex >= mPartsCount)
        return;

    auto* shoot = reinterpret_cast<uking::act::VacuumShoot*>(mShootStorage);
    uking::act::calcAndShootVacuumPartsActor(shoot, &target_pos);

    sead::Vector3f dir = target_pos - mActor->getMtx().getTranslation();
    dir.normalize();

    mHasHoldTargetPos = true;
    mTargetPos = target_pos + dir * *mBulletOffset_s;

    if (mPartsIndex == 0)
        shoot->mActorPartsName = mPartsKey2_s.getStringTop();
    else
        shoot->mActorPartsName = mPartsKey3_s.getStringTop();

    ++mPartsIndex;
}

void PreductVacuumBurstShoot::leave_() {
    HoverPredictVacuumShoot::leave_();
}

void PreductVacuumBurstShoot::loadParams_() {
    HoverPredictVacuumShoot::loadParams_();
    getStaticParam(&mBulletOffset_s, "BulletOffset");
    getStaticParam(&mPartsKey2_s, "PartsKey2");
    getStaticParam(&mPartsKey3_s, "PartsKey3");
}

void PreductVacuumBurstShoot::calc_() {
    HoverPredictVacuumShoot::calc_();
}

}  // namespace uking::action
