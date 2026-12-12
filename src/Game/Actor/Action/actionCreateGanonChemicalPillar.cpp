#include "Game/Actor/Action/actionCreateGanonChemicalPillar.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"

namespace uking::action {

CreateGanonChemicalPillar::CreateGanonChemicalPillar(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

CreateGanonChemicalPillar::~CreateGanonChemicalPillar() {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mProcLink, &accessor);
    accessor.deleteLater(ksys::act::BaseProc::DeleteReason::_0);
}

// NON_MATCHING: the compiler merges the two identical `return true` blocks into a single shared
// block instead of emitting one block per return site.
bool CreateGanonChemicalPillar::init_(sead::Heap* heap) {
    if (uking::ai::isActorSpawnBlocked())
        return true;

    ksys::act::InstParamPack params;
    params->add(*mAttackPower_s + *mAddAtkPower_m, "AttackPower");
    params->add(*mScaleTime_s, "ScaleTime");
    ksys::act::ActorCreator::addScale(params, 1.0f);
    params->add(*mAtMinDamage_s, "AtMinDamage");

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        mCreateActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params,
        true, false);
    if (!sead::IsDerivedFrom<ksys::act::Actor>(actor))
        return false;

    actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_2000);
    mProcLink.acquire(actor, false);
    return true;
}

void CreateGanonChemicalPillar::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void CreateGanonChemicalPillar::leave_() {
    ksys::act::ai::Action::leave_();
}

void CreateGanonChemicalPillar::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mAtMinDamage_s, "AtMinDamage");
    getStaticParam(&mScaleTime_s, "ScaleTime");
    getStaticParam(&mMaxScale_s, "MaxScale");
    getStaticParam(&mCreateActorName_s, "CreateActorName");
    getMapUnitParam(&mAddAtkPower_m, "AddAtkPower");
}

// NON_MATCHING: only instruction scheduling differs; the same loads, stores and calls are emitted
// in a different order.
void CreateGanonChemicalPillar::calc_() {
    if (!mProcLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mProcLink, &accessor);

    const sead::Vector3f scale(*mMaxScale_s, *mMaxScale_s, *mMaxScale_s);

    sead::Matrix34f mtx(sead::Matrix33f::ident, mActor->getMtx().getTranslation());
    mtx(1, 3) += 1.0f;

    // The pillar's velocity and angular velocity are left untouched.
    const sead::Vector3f* const no_vector = nullptr;
    accessor.setProperties(mtx, *no_vector, *no_vector, scale, false, 0, -1);

    mActor->sleep(ksys::act::BaseProc::SleepWakeReason::_0);
}

}  // namespace uking::action
