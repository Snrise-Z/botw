#include "Game/Actor/AI/aiGanonBeastReaction.h"

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actGanonBeast.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

GanonBeastReaction::GanonBeastReaction(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GanonBeastReaction::~GanonBeastReaction() = default;

bool GanonBeastReaction::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The message type temporary is assigned a stack slot four
// bytes below the original's; all calls, conditions and stored values are identical.
void GanonBeastReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsWigReaction);

    if (uking::act::isGanonBeastLifeZero(mActor)) {
        // Tell the player that the four-footed beast has died.
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(), ksys::MessageType(0x080000c1),
                                 nullptr, false);
        changeChild("死亡");
    } else if (uking::act::isGanonBeastFormChangeLifeMaybe(mActor)) {
        changeChild("形態変化ダメージ");
    } else {
        changeChild("弱点ヒット");
    }
}

// NON_MATCHING: pure codegen difference. The message type temporary is assigned a stack slot four
// bytes below the original's; all calls, branches and stored values are identical.
void GanonBeastReaction::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        setFinished();
    } else if (child->isChangeable()) {
        auto* actor = mActor;
        if (!isCurrentChild("死亡") && uking::act::isGanonBeastLifeZero(actor)) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&uking::act::PlayerInfo::getSomeProcLink(), &accessor);
            actor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                    ksys::MessageType(0x080000c1), nullptr, false);
            changeChild("死亡");
            return;
        }
    }

    if (isCurrentChild("弱点ヒット")) {
        auto* damage_mgr = uking::act::getDamageMgrDerived(mActor);
        if (damage_mgr && static_cast<s32>(damage_mgr->getDamage()) >= 1) {
            if (uking::act::isGanonBeastFormChangeLifeMaybe(mActor))
                changeChild("形態変化ダメージ");
            else
                changeChild("弱点ヒット");
        }
    }
}

void GanonBeastReaction::leave_() {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsWigReaction);
}

// NON_MATCHING: pure codegen difference. The parameter name string is kept in a different register
// and the last destination address is computed later, which also changes the stack frame size; the
// four calls and their order are identical.
void GanonBeastReaction::loadParams_() {
    getStaticParam(&mASSlot_s, "ASSlot");
    getAITreeVariable(&mWeakPointAliveFlag_a, "WeakPointAliveFlag");
    getAITreeVariable(&mWeakPointActiveFlag_a, "WeakPointActiveFlag");
    getAITreeVariable(&mIsWeakPointAppearMode_a, "IsWeakPointAppearMode");
}

}  // namespace uking::ai
