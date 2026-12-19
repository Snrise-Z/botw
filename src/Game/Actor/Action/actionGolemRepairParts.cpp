#include "Game/Actor/Action/actionGolemRepairParts.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGolemChemicalController.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::action {

// NON_MATCHING: the IgnoreSmallHitDamageCallback fields are zeroed in a different order and the
// actor pointer is loaded later than in the original (pure instruction scheduling difference).
GolemRepairParts::GolemRepairParts(const InitArg& arg)
    : ActionWithAS(arg), mRepairPartsSender(*getActor()) {
    mRepairPartsSender.mProcLink.mLock.lock();
    mRepairPartsSender.mProcLink.mLink.acquire(getActor(), false);
    mRepairPartsSender.mProcLink.mLock.unlock();
}

GolemRepairParts::~GolemRepairParts() = default;

bool GolemRepairParts::init_(sead::Heap* heap) {
    return ActionWithAS::init_(heap);
}

void GolemRepairParts::enter_(ksys::act::ai::InlineParamPack* params) {
    ActionWithAS::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    uking::ai::addDamageCallback(getActor(), 4, &mDamageCallback);
    mFlags.reset(Flag::Changeable);
    sendMessageToRepairParts();
}

void GolemRepairParts::leave_() {
    uking::ai::removeDamageCallbackTiming(getActor(), &mDamageCallback);
    StopBase::leave_();
}

void GolemRepairParts::loadParams_() {
    StopBase::loadParams_();
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mTgtBodyName_s, "TgtBodyName");
    getStaticParam(&mChmObjectName_s, "ChmObjectName");
    uking::ai::loadPartsParamsByIndex(&mPartParams[0], this, 0);
    uking::ai::loadPartsParamsByIndex(&mPartParams[1], this, 1);
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

void GolemRepairParts::calc_() {
    ActionWithAS::calc_();

    auto* as_list = getActor()->getASList();
    if (as_list && as_list->invokeSequenceCallback(0x45, nullptr, 0, 0,
                                                   &ksys::as::getASEventForFirstSlot, 0, true))
        resetPartRigidBodyAndChemical();

    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: the actor and the parts list are kept in different callee-saved registers than
// in the original (pure register allocation difference).
void GolemRepairParts::sendMessageToRepairParts() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor());
    if (!enemy)
        return;

    auto* parts = enemy->getPartsActorList();
    for (auto& params : mPartParams) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&ksys::act::getActorPartsActor(parts, params.mPartsKey), &accessor);
        if (accessor.hasProc() && accessor.isStateCalc())
            mRepairPartsSender.sendMessage(*accessor.getMessageTransceiverId(), true);
    }
}

// NON_MATCHING: the part owner pointer is copied into the first argument register for both calls,
// where the original only sets it before the first one (pure register allocation difference).
void GolemRepairParts::resetPartRigidBodyAndChemical() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(getActor());
    if (!enemy)
        return;

    if (auto* physics = enemy->getPhysics()) {
        sleepPartActorAndResetOwnerPartBodiesAndShape(enemy, getActor(), mPartParams[0].mPartsKey);
        sleepPartActorAndResetOwnerPartBodiesAndShape(enemy, getActor(), mPartParams[1].mPartsKey);

        if (auto* body = physics->findRigidBody(uking::act::getStr_Tgt(), mTgtBodyName_s))
            physics->resetRigidBodyParam(body);
    }

    auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(
        *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a));
    if (controller) {
        if (auto* part = controller->findPartByName(mChmObjectName_s))
            uking::act::activateGolemPartChemical(part);
    }
}

}  // namespace uking::action
