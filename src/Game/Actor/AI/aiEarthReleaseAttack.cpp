#include "Game/Actor/AI/aiEarthReleaseAttack.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EarthReleaseAttack::EarthReleaseAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EarthReleaseAttack::~EarthReleaseAttack() {
    if (mHandle.isAllocatedOrFailed())
        mHandle.deleteProc();

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& name = mEarthReleasePartsName_s;
        auto* parts = enemy->getPartsActorList();
        ksys::act::removeActorPartsActorRef(parts, name);
    }
}

bool EarthReleaseAttack::init_(sead::Heap* heap) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        const sead::SafeString& name = mEarthReleasePartsName_s;
        auto* parts = enemy->getPartsActorList();
        ksys::act::addActorPartsActorRef(parts, name, heap);
    }
    return true;
}

void EarthReleaseAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    requestCreateEarthReleaseActor();
    changeToPriorAction();
}

void EarthReleaseAttack::leave_() {
    mHandle.deleteProc();
}

void EarthReleaseAttack::calc_() {
    if (mHandle.hasProcCreationFailed())
        mHandle.deleteProcIfFailed();

    if (!mHandle.isAllocatedOrFailed())
        requestCreateEarthReleaseActor();

    if (isFinished() || isFailed())
        return;

    auto* child = getCurrentChild();
    if (!child)
        return;

    if (!child->isFinished() && !child->isFailed())
        return;

    // The original queries the child's failure state once more here; the result is unused.
    child->isFailed();

    if (*mUseAfterAction_s && isCurrentChild("先行動")) {
        ksys::act::ai::InlineParamPack params;
        changeChild("後行動", &params);
    } else {
        setFinished();
    }
}

void EarthReleaseAttack::requestCreateEarthReleaseActor() {
    if (mHandle.isAllocatedOrFailed())
        return;

    if (mHandle.hasProcCreationFailed())
        mHandle.deleteProcIfFailed();

    ksys::act::InstParamPack params;
    addCreateParams(&params);

    ksys::act::ActorCreator::instance()->requestCreateActor(
        mEarthReleaseActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
        &mHandle, &params, nullptr, 2);
}

// NON_MATCHING: the compiler schedules the stores that set up the first parameter (@P) and the
// temporary string address differently; the instructions and behaviour are otherwise identical.
void EarthReleaseAttack::addCreateParams(ksys::act::InstParamPack* params) {
    auto& inst = *params;
    inst->addPosition(mActor->getMtx().getTranslation());
    inst->add(*mAttackPower_s, "AttackPower");
    inst->add(*mEnlargeTime_s, "ScaleTime");
    inst->add(*mRange_s, "Range");
    ksys::act::ActorCreator::addScale(inst, *mScale_s);
}

void EarthReleaseAttack::changeToPriorAction() {
    ksys::act::ai::InlineParamPack params;
    params.addPointer(&mHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
    params.addVec3(*uking::ai::getEnemyTargetPos(mActor), "TargetPos", -1);
    changeChild("先行動", &params);
}

void EarthReleaseAttack::loadParams_() {
    getStaticParam(&mAttackPower_s, "AttackPower");
    getStaticParam(&mEnlargeTime_s, "EnlargeTime");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mScale_s, "Scale");
    getStaticParam(&mUseAfterAction_s, "UseAfterAction");
    getStaticParam(&mEarthReleaseActorName_s, "EarthReleaseActorName");
    getStaticParam(&mEarthReleasePartsName_s, "EarthReleasePartsName");
}

}  // namespace uking::ai
