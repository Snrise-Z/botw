#include "Game/Actor/AI/aiRemainsFireBattleMove.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actRemains.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/ActorSystem/actLodState.h"

namespace uking::ai {

RemainsFireBattleMove::RemainsFireBattleMove(const InitArg& arg)
    : Ai(arg), mSender(&getActor()->getMessageTransceiver()), mBroadCast(*getActor()) {}

RemainsFireBattleMove::~RemainsFireBattleMove() = default;

bool RemainsFireBattleMove::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the broadcast sender address is materialised before the spin lock is taken instead
// of between the lock and the send; codegen only.
void RemainsFireBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsBroadcastAcked = false;

    auto* actor = getActor();
    mBroadCast.mPayload.lock.lock();
    mBroadCast.mPayload.link.acquire(actor, false);
    mBroadCast.mPayload.lock.unlock();
    sendMessageToRegistedBroadCastTag(getActor(), &mBroadCast, nullptr);

    // When entering the move AI the physics transform is snapped to the grid on the next calc.
    if (auto* remains = sead::DynamicCast<uking::act::Remains>(getActor()))
        remains->mShouldSnapPhysicsTransform = true;

    if (handlePendingChildChange())
        return;

    changeChild("待機");
}

// NON_MATCHING: the broadcast sender address is materialised before the spin lock is taken instead
// of between the lock and the send; codegen only.
bool RemainsFireBattleMove::reenter_(ksys::act::ai::ActionBase* other, bool x) {
    if (!ksys::act::ai::ActionBase::reenter_(other, true))
        return false;

    if (!sead::DynamicCast<ksys::act::ai::Ai>(other))
        return false;

    mIsBroadcastAcked = false;

    auto* actor = getActor();
    mBroadCast.mPayload.lock.lock();
    mBroadCast.mPayload.link.acquire(actor, false);
    mBroadCast.mPayload.lock.unlock();
    sendMessageToRegistedBroadCastTag(getActor(), &mBroadCast, nullptr);
    return true;
}

void RemainsFireBattleMove::handlePendingChildChange_() {
    const sead::SafeString name = mChildren[mPendingChildIdx]->getName();

    if (name == "攻撃")
        changeToAttack();
    else if (name == "移動")
        changeChild("移動");
    else
        changeChild("待機");
}

// NON_MATCHING: the lod flag update is interleaved with the InlineParamPack setup in the
// original and the copied player position is addressed through the frame pointer; codegen only.
void RemainsFireBattleMove::changeToAttack() {
    mActor->getLodState()->getFlags10().set(0x40);

    const sead::Vector3f player_pos = uking::act::getPlayerPosition();
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(player_pos, "TargetPos", -1);
    changeChild("攻撃", &pack);
}

// NON_MATCHING: the original keeps the address of the actor member in a callee-saved register
// throughout the function, uses an equivalent form for the damage check and schedules the
// remaining loads, broadcast sender address and player position copy differently; codegen only.
void RemainsFireBattleMove::calc_() {
    if (isCurrentChild("待機")) {
        auto* dmg = mActor->getDamageMgr();
        if (dmg && dmg->getReactionType() == 4 && static_cast<s32>(dmg->getDamage()) > 0) {
            changeChild("移動");
            return;
        }
    }

    if (mActor->checkBasicSig() && !isCurrentChild("攻撃")) {
        changeToAttack();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("攻撃")) {
            changeChild("待機");
            mActor->getLodState()->getFlags10().reset(0x40);

            if (!mIsBroadcastAcked) {
                auto* actor = getActor();
                mBroadCast.mPayload.lock.lock();
                mBroadCast.mPayload.link.acquire(actor, false);
                mBroadCast.mPayload.lock.unlock();
                sendMessageToRegistedBroadCastTag(getActor(), &mBroadCast, nullptr);
            }

            sendMessageToRegistedBroadCastTag(getActor(), &mSender, nullptr);
            return;
        }

        // The move child keeps running on its own; nothing to do once it has finished.
        if (isCurrentChild("移動")) {
        }
    }

    if (isCurrentChild("攻撃")) {
        auto* attack_child = getCurrentChild();
        const sead::Vector3f player_pos = uking::act::getPlayerPosition();
        attack_child->setDynamicParam(player_pos, "TargetPos");
    }
}

void RemainsFireBattleMove::leave_() {
    mActor->getLodState()->getFlags10().reset(0x40);
}

bool RemainsFireBattleMove::handleAck_(const ksys::MessageAck& ack) {
    if (!mBroadCast.handleAck(ack))
        return false;

    if (mBroadCast.mAckSuccess)
        mIsBroadcastAcked = true;

    return true;
}

void RemainsFireBattleMove::loadParams_() {}

}  // namespace uking::ai
