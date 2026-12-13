#include "Game/Actor/Action/actionEmitElectricWaterBall.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Chemical/chmObject.h"

namespace uking::action {

EmitElectricWaterBall::EmitElectricWaterBall(const InitArg& arg) : ksys::act::ai::Action(arg) {}

EmitElectricWaterBall::~EmitElectricWaterBall() {
    if (mProcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mProcLink, &accessor);
        if (accessor.hasProc() && accessor.isStateSleep())
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

bool EmitElectricWaterBall::init_(sead::Heap* heap) {
    if (!aiEmitElectricWaterBallInit() && !uking::ai::isActorSpawnBlocked())
        return false;

    return true;
}

// Spawns the "ElectricWaterBall" bullet actor and hands the emitter's chemical element over to it.
// NON_MATCHING: only the stack slots that hold the temporary InstParamPack parameter values
// differ from the original; the emitted instructions and the logic are identical.
bool EmitElectricWaterBall::aiEmitElectricWaterBallInit() {
    ksys::act::InstParamPack params;
    params->add(0, "AttackPower");
    params->add(1.0f, "ScaleTime");
    params->add(0.0f, "Range");
    ksys::act::ActorCreator::addScale(params, 1.0f);
    params->addMatrix(mActor->getMtx());

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        "ElectricWaterBall", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params,
        false, false);
    if (!sead::IsDerivedFrom<ksys::act::Actor>(actor))
        return false;

    if (auto* object = actor->getChemicalObject(0)) {
        if (auto* chemical = mActor->getChemical()) {
            object->setScale(1.0f);
            object->setElementType(chemical->mElementType);
        }
    }

    if (sead::IsDerivedFrom<uking::act::Bullet>(actor)) {
        auto* bullet = static_cast<uking::act::Bullet*>(actor);
        bullet->setAttackerMaybe(mActor);
        bullet->setOwner(mActor);
    }

    mProcLink.acquire(actor, false);
    actor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    return true;
}

void EmitElectricWaterBall::enter_(ksys::act::ai::InlineParamPack* params) {
    if (mProcLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mProcLink, &accessor);
        if (accessor.isStateSleep())
            accessor.setProperties(mActor->getMtx(), nullptr, nullptr, nullptr, false, 0, -1);
    }

    setFinished();
}

void EmitElectricWaterBall::leave_() {
    ksys::act::ai::Action::leave_();
}

void EmitElectricWaterBall::loadParams_() {
    getStaticParam(&mActorName_s, "ActorName");
}

void EmitElectricWaterBall::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
