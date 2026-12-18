#include "Game/Actor/AI/aiLynelNormal.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiIsPlayerOrWolfLinkActorFilter.h"
#include "Game/Actor/AI/aiTargetInfo.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessWorrySensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

LynelNormal::LynelNormal(const InitArg& arg) : LandHumEnemyNormal(arg) {}

LynelNormal::~LynelNormal() = default;

bool LynelNormal::init_(sead::Heap* heap) {
    if (!LandHumEnemyNormal::init_(heap))
        return false;

    mAlarmReceived = false;
    mAlarmPoint = 0;
    return true;
}

void LynelNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    LandHumEnemyNormal::enter_(params);
}

void LynelNormal::leave_() {
    LandHumEnemyNormal::leave_();
}

void LynelNormal::loadParams_() {
    LandHumEnemyNormal::loadParams_();
    getAITreeVariable(&mLynelAreaAlarmPoint_a, "LynelAreaAlarmPoint");
    getAITreeVariable(&mLynelAIFlags_a, "LynelAIFlags");
    getAITreeVariable(&mLynelNoticeAttackRepeatNum_a, "LynelNoticeAttackRepeatNum");
}

// NON_MATCHING: the compiler chose the opposite compare condition and operand order for the flag
// update select; the flag word it computes is the same.
void LynelNormal::calc_() {
    if (mAlarmReceived)
        *mLynelAIFlags_a |= cFlagKeepTarget;
    else
        *mLynelAIFlags_a &= ~cFlagKeepTarget;

    *mLynelAreaAlarmPoint_a = mAlarmPoint;

    LandHumEnemyNormal::calc_();

    mAlarmReceived = false;
    mAlarmPoint = 0;
}

// NON_MATCHING: the compiler keeps the message reference and the address of the alarm receiver in
// the other callee-saved registers; the rest of the sequence is identical.
bool LynelNormal::handleMessage_(const ksys::Message& message) {
    if (message.getType().value != MessageReceiverAlarmLynel::cMessageType)
        return EnemyNormal::handleMessage_(message);

    auto* payload = static_cast<MessageReceiverAlarmLynel::Payload*>(message.getUserData());
    if (!payload)
        return EnemyNormal::handleMessage_(message);

    payload->lock.lock();
    mAlarmReceiver.mValue = payload->value;
    payload->lock.unlock();

    mAlarmReceiver.mReceived = true;
    mAlarmReceiver.mSource = message.getSource();

    mAlarmPoint = sead::Mathi::max(mAlarmPoint, mAlarmReceiver.mValue);
    mAlarmReceived = true;
    mAlarmReceiver.mReceived = false;
    mAlarmReceiver.mLink.reset();
    uking::act::MessageReceiverLink& receiver = mAlarmReceiver;
    receiver.resetPayload();
    return true;
}

void LynelNormal::changeToWait() {
    *mLynelNoticeAttackRepeatNum_a = 0;
    EnemyNormal::changeToWait();
}

bool LynelNormal::findNoticeTarget(TargetInfo* target, NextState& next) {
    if (next.state == 0 && (next.noticeFlags & 0x42) == 0) {
        if (auto* awareness = getActor()->getAwareness()) {
            IsPlayerOrWolfLinkActorFilter filter(getActor());
            while (auto* worry = awareness->mWorrySensor) {
                auto* source = worry->getSourcePool().getNextSource(&filter);
                if (!source)
                    break;

                if (isOutsideTerritory(source->getLastPos(), source->getTargetLink(), false))
                    continue;

                initNoticeTargetFromAwarenessInstance(target, source);
                target->mFlags |= 1;
                return true;
            }
        }
    }

    return LandHumEnemyNormal::findNoticeTarget(target, next);
}

void LynelNormal::setNoticeTarget(s32 notice_type, TargetInfo* target) {
    LandHumEnemyNormal::setNoticeTarget(notice_type, target);

    switch (notice_type) {
    case 0:
    case 1:
        *mLynelNoticeAttackRepeatNum_a = 0;
        break;
    default:
        break;
    }
}

void LynelNormal::getNextStateOnChildEnd(NextState& out) {
    LandHumEnemyNormal::getNextStateOnChildEnd(out);

    if (out.state == 0 && isCurrentChild("プレイヤー発見"))
        out.state = 3;
}

bool LynelNormal::overrideNextState(NextState& next) {
    if (next.state != 3)
        return false;

    const sead::Vector3f* pos = getEnemyNoticePos(getActor());
    ksys::act::ai::InlineParamPack params;
    params.addVec3(*pos, "TargetPos", -1);
    changeChild("プレイヤー見失い", &params);
    return true;
}

void LynelNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    LandHumEnemyNormal::getNoticeResponse(out, notice_type);

    const s32 type = getNoticeType(notice_type);
    if (out.state != -1 || !isCurrentChild("攻撃反応"))
        return;

    if (type == 9) {
        out.state = 9;
    } else if (type == 2) {
        out.noticeFlags |= 0x480;
        out.state = 2;
    }
}

// The alarm receiver is implemented in this file, like in the original: its destructor has to be
// defined in the same translation unit as the destructor of the AI that owns a receiver for the
// compiler to inline the (empty) derived destructor into it.
MessageReceiverAlarmLynel::~MessageReceiverAlarmLynel() = default;

int MessageReceiverAlarmLynel::receive(const ksys::Message& message) {
    if (message.getType().value != cMessageType)
        return false;

    auto* payload = static_cast<Payload*>(message.getUserData());
    if (!payload)
        return false;

    payload->lock.lock();
    mValue = payload->value;
    payload->lock.unlock();

    mReceived = true;
    mSource = message.getSource();
    return true;
}

void MessageReceiverAlarmLynel::resetPayload() {}

}  // namespace uking::ai
