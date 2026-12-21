#include "Game/Actor/AI/aiPriestBossBlowoffReadyReaction.h"

#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Defined in this translation unit so that the complete-object destructor is still emitted while
// remaining available for inlining into ~PriestBossBlowoffReadyReaction.
MessageSenderPriestBossIronBallCtrl::~MessageSenderPriestBossIronBallCtrl() = default;

PriestBossBlowoffReadyReaction::PriestBossBlowoffReadyReaction(const InitArg& arg)
    : ksys::act::ai::Ai(arg), mIronBallCtrlSender(*mActor) {}

PriestBossBlowoffReadyReaction::~PriestBossBlowoffReadyReaction() = default;

bool PriestBossBlowoffReadyReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestBossBlowoffReadyReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    sendBlowoffMsgToEntryActors();
}

void PriestBossBlowoffReadyReaction::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PriestBossBlowoffReadyReaction::loadParams_() {
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

void PriestBossBlowoffReadyReaction::calc_() {
    setFinished();
}

void PriestBossBlowoffReadyReaction::sendBlowoffMsgToEntryActors() {
    auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
        *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
    if (!unit)
        return;

    unit->resetIronBallHitCount();

    for (s32 i = 0; i < 8; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (!unit->acquireEntryActor(i + 0xb, &accessor))
            continue;

        auto& payload = mIronBallCtrlSender.mPayload;
        payload.mLock.lock();
        // Tells the iron ball to stop and blow away.
        payload.mCommand = 1;
        payload.mPos = sead::Vector3f::zero;
        payload.mLock.unlock();

        mIronBallCtrlSender.sendMessage(*accessor.getMessageTransceiverId(), false);
    }
}

}  // namespace uking::ai
