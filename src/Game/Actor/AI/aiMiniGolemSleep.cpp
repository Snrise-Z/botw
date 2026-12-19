#include "Game/Actor/AI/aiMiniGolemSleep.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actEnemy.h"
#include "Game/Actor/actGolemChemicalController.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// Clears the payload that a message receiver copied into itself.
void resetMessageReceiver(uking::act::MessageReceiverLink& receiver) {
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
}

}  // namespace

MiniGolemSleep::MiniGolemSleep(const InitArg& arg) : SleepNormal(arg) {}

// NON_MATCHING: the inlined MessageReceiverEnemyNotice destructor recomputes the target link's
// address for the second reset instead of keeping it in a callee-saved register (pure register
// allocation difference).
MiniGolemSleep::~MiniGolemSleep() = default;

bool MiniGolemSleep::init_(sead::Heap* heap) {
    return SleepNormal::init_(heap);
}

void MiniGolemSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    SleepNormal::enter_(params);

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mLifeGageState = 1;

    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.set(0xc00);

    ksys::act::disableAllAttClients(mActor);

    resetMessageReceiver(mNoticeReceiver);

    auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
    if (auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base)) {
        for (auto& part : controller->mParts)
            uking::act::applyGolemPartSleepChemicalState(&part);
    }
}

void MiniGolemSleep::leave_() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mLifeGageState = 0;

    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.reset(0xc00);

    auto* base = *static_cast<uking::AITreeVariableBase**>(mGolemChemicalController_a);
    if (auto* controller = sead::DynamicCast<uking::act::GolemChemicalController>(base)) {
        for (s32 i = 0; i < controller->mParts.size(); ++i)
            controller->mParts[i].reset();
    }

    ksys::act::enableAllAttClients(mActor);

    resetMessageReceiver(mNoticeReceiver);

    SleepNormal::leave_();
}

void MiniGolemSleep::calc_() {
    SleepNormal::calc_();
}

bool MiniGolemSleep::handleMessage_(const ksys::Message& message) {
    return mNoticeReceiver.receive(message);
}

bool MiniGolemSleep::shouldWakeUp() {
    return mNoticeReceiver.mReceived;
}

void MiniGolemSleep::loadParams_() {
    SleepNormal::loadParams_();
    getAITreeVariable(&mGolemChemicalController_a, "GolemChemicalController");
}

}  // namespace uking::ai
