#include "Game/Actor/AI/aiGolemSleepNormal.h"

#include "Game/Actor/actGiantEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::ai {

GolemSleepNormal::GolemSleepNormal(const InitArg& arg)
    : SleepNormal(arg), mEnableLockOn(*mActor), mDisableLockOn(*mActor) {}

// NON_MATCHING: both destructor variants call the two out-of-line sender destructors instead
// of inlining their MessageSender vtable stores. Disable is destroyed before Enable, followed
// by the damage callback (which unregisters itself if still linked) and SleepNormal.
GolemSleepNormal::~GolemSleepNormal() = default;

bool GolemSleepNormal::init_(sead::Heap* heap) {
    return SleepNormal::init_(heap);
}

void GolemSleepNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    SleepNormal::enter_(params);
}

void GolemSleepNormal::leave_() {
    SleepNormal::leave_();

    if (auto* giant = sead::DynamicCast<act::GiantEnemy>(mActor)) {
        giant->mLifeGageState = 4;
        giant->setIkSuspended(false);
    }
    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.reset(0xc00);
    ksys::act::enableAllAttClients(mActor);

    if (!isActorDeletedOrDeleting()) {
        if (auto* enemy = sead::DynamicCast<act::Enemy>(mActor)) {
            for (auto* part : *enemy->getPartsActorList()) {
                if (part->mLink.hasProc())
                    mEnableLockOn.sendMessageToProcLink(&part->mLink, true);
            }
        }
    }
    act::setGolemLegsMaxLinearVelocity(mActor, 200.0f);
}

void GolemSleepNormal::loadParams_() {
    SleepNormal::loadParams_();
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

bool GolemSleepNormal::handleAck_(const ksys::MessageAck& ack) {
    return mDisableLockOn.handleAck(ack) || mEnableLockOn.handleAck(ack);
}

void GolemSleepNormal::changeToWakeUp() {
    if (auto* giant = sead::DynamicCast<act::GiantEnemy>(mActor))
        giant->setIkSuspended(false);
    act::setGolemLegsMaxLinearVelocity(mActor, 30.0f);
    changeChild("起き上がる", nullptr);
}

}  // namespace uking::ai
