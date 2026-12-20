#include "Game/Actor/AI/aiLinkageEnemyNormal.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LinkageEnemyNormal::LinkageEnemyNormal(const InitArg& arg) : EnemyNormal(arg) {}

// NON_MATCHING: the original inlines MessageReceiverTargetNotice::~MessageReceiverTargetNotice()
// into this destructor; that destructor is defined out of line, so this one calls it instead.
// Codegen only.
LinkageEnemyNormal::~LinkageEnemyNormal() = default;

bool LinkageEnemyNormal::init_(sead::Heap* heap) {
    return EnemyNormal::init_(heap);
}

void LinkageEnemyNormal::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyNormal::enter_(params);
}

void LinkageEnemyNormal::leave_() {
    EnemyNormal::leave_();
}

void LinkageEnemyNormal::loadParams_() {
    EnemyNormal::loadParams_();
}

// NON_MATCHING: clang devirtualises the resetPayload() call to a direct call instead of
// dispatching through the vtable (all other instructions and the control flow are identical).
void LinkageEnemyNormal::calc_() {
    getCurrentChild();

    if (isCurrentChild("連携") || !mNoticeReceiver.mReceived) {
        EnemyNormal::calc_();
        return;
    }

    changeToCoordinateChild(mNoticeReceiver.getTargetLink());
    mNoticeReceiver.mReceived = false;
    mNoticeReceiver.mLink.reset();
    mNoticeReceiver.resetPayload();
}

void LinkageEnemyNormal::changeToCoordinateChild(const ksys::act::BaseProcLink& target) {
    mStateFlags &= ~8u;

    if (auto* awareness = getActor()->getAwareness())
        awareness->setSensorScale(1.0f);

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(target, "TargetActor", -1);
    changeChild("連携", &pack);
}

bool LinkageEnemyNormal::handleMessage_(const ksys::Message& message) {
    if (!isChangeable())
        return EnemyNormal::handleMessage_(message);

    if (!(mNoticeReceiver.receive(message) & 1))
        return EnemyNormal::handleMessage_(message);

    return true;
}

void LinkageEnemyNormal::getNoticeResponse(NextState& out, s32 notice_type) {
    if (isCurrentChild("連携"))
        out.state = -1;
    else
        EnemyNormal::getNoticeResponse(out, notice_type);
}

void LinkageEnemyNormal::getNoticeResponseOnChildEnd(NextState& out, s32 notice_type) {
    if (!isCurrentChild("連携")) {
        EnemyNormal::getNoticeResponseOnChildEnd(out, notice_type);
        return;
    }

    const s32 type = getNoticeType(notice_type);
    switch (type) {
    case 0:
    case 1:
    case 4:
        out.noticeFlags |= 6;
        out.state = type;
        out.flags = 2;
        break;
    default:
        out.state = -1;
        break;
    }
}

}  // namespace uking::ai
