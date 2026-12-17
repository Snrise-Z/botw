#include "Game/Actor/AI/aiEnemyFortressMgrTag.h"

#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::ai {

// The notice messages that this AI relays to every actor registered with the fortress' AI: the
// enemy notice, the attacker notice and the caution position.
constexpr u32 cEnemyNoticeMessageType = 0x08000006;
constexpr u32 cAttackerNoticeMessageType = 0x08000017;
constexpr u32 cCautionAtPosMessageType = 0x080000c0;

EnemyFortressMgrTag::EnemyFortressMgrTag(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyFortressMgrTag::~EnemyFortressMgrTag() = default;

bool EnemyFortressMgrTag::init_(sead::Heap* heap) {
    *static_cast<RegistedActorUnit**>(mRegistedActorUnit_a) = &mRegistedActorUnit;
    mRegistedActorUnit.mRegistedActorSet.setProc(getActor());
    return true;
}

// NON_MATCHING: the two static params are dereferenced and their stores are emitted in a
// different order. Codegen only (instruction scheduling).
void EnemyFortressMgrTag::enter_(ksys::act::ai::InlineParamPack* params) {
    mRegistedActorUnit.mRegistedActorSet.acquire(false);

    mCheckInterval = *mCheckInterval_s;
    mChangePer = static_cast<s32>(*mChangePer_s);
    mTimer = static_cast<f32>(mCheckInterval);
    mShouldTalk = false;
    mState = -1;

    changeChild("待機", nullptr);
}

void EnemyFortressMgrTag::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyFortressMgrTag::loadParams_() {
    getStaticParam(&mCheckInterval_s, "CheckInterval");
    getStaticParam(&mChangePer_s, "ChangePer");
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

// NON_MATCHING: the timer is reloaded relative to the manager instead of through the address
// that was just passed to Timer::update. Codegen only (register allocation).
void EnemyFortressMgrTag::calc_() {
    mActor->refreshState();
    mRegistedActorUnit.mRegistedActorSet.calc();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        mTimer = static_cast<f32>(mCheckInterval);
        mShouldTalk = false;
        changeChild("待機");
        return;
    }

    if (child->isChangeable() && isCurrentChild("待機") && mShouldTalk) {
        changeChild("会話");
        return;
    }

    if (!isCurrentChild("待機") || mShouldTalk)
        return;

    if (mChangePer < 1)
        return;

    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer > 0.0f)
        return;

    const f32 chance = sead::GlobalRandom::instance()->getF32() * 100.0f;
    mShouldTalk = chance < static_cast<f32>(mChangePer);
    if (!mShouldTalk)
        mTimer = static_cast<f32>(mChangePer);
}

bool EnemyFortressMgrTag::handleMessage_(const ksys::Message& message) {
    const u32 type = message.getType().value;
    if (type == cEnemyNoticeMessageType || type == cAttackerNoticeMessageType ||
        type == cCautionAtPosMessageType)
        mRegistedActorUnit.mRegistedActorSet.sendMessageToAll(message.getType(),
                                                              message.getUserData());

    return mRegistedActorUnit.mRegistedActorSet.handleMessage(message);
}

bool EnemyFortressMgrTag::handleAck_(const ksys::MessageAck& ack) {
    return mRegistedActorUnit.mRegistedActorSet.handleAck(ack);
}

}  // namespace uking::ai
