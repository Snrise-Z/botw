#include "Game/Actor/AI/aiAttackGrave.h"

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::ai {

AttackGrave::AttackGrave(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the destructor of mDetonateBombReceiver is called instead of being inlined (it is
// defined out of line in aiMessageReceiverDetonateBomb.cpp); the teardown performed is identical.
AttackGrave::~AttackGrave() = default;

bool AttackGrave::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void AttackGrave::enter_(ksys::act::ai::InlineParamPack* params) {
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);

    if (auto* xlink = getActor()->getXLink())
        xlink->mFlags &= ~static_cast<u32>(ksys::xlink::ActorEffects::Flag::Disabled);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
    pack.addActor(uking::act::PlayerInfo::getSomeProcLink(), "TargetActor", -1);
    changeChild("先行動", &pack);
}

// NON_MATCHING: the compiler gives the second isCurrentChild temporary a different stack slot
// and merges the two stores that initialise it into a single pair store; every other instruction
// (including the unused pack that the original also constructs) matches.
void AttackGrave::calc_() {
    if (isCurrentChild("中行動") || isCurrentChild("先行動")) {
        if (mCallCancelReceiver.mReceived) {
            getActor()->deleteAndCreateDropAndEmit(0);
            return;
        }
    }

    if (isCurrentChild("後行動")) {
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
        getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    }

    if (auto* child = getCurrentChild(); child->isFinished() || child->isFailed()) {
        if (isCurrentChild("先行動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
            if (getCurrentChild()->isFailed())
                changeChild("後行動", &pack);
            else
                changeChild("中行動", &pack);
        } else if (isCurrentChild("中行動")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
            changeChild("後行動", &pack);
        } else {
            setFinished();
        }
    }

    if (isCurrentChild("先行動")) {
        ksys::act::ai::InlineParamPack pack;
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        if (!uking::act::PlayerBase::isParagliderOut(accessor)) {
            sead::Vector3f target_pos;
            accessor.getActorMtx().getTranslation(target_pos);
            getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
        }
        if (mDetonateBombReceiver.mReceived) {
            ksys::act::ai::InlineParamPack target_pack;
            target_pack.addVec3(uking::act::getPlayerPosition(), "TargetPos", -1);
            changeChild("中行動", &target_pack);
        }
    }
}

void AttackGrave::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AttackGrave::loadParams_() {}

// NON_MATCHING: the compiler places the `return false` block before the flag-reset block instead
// of after it; the instructions and the function size are otherwise identical.
bool AttackGrave::handleMessage_(const ksys::Message& message) {
    if (mDetonateBombReceiver.receive(message) & 1)
        return true;

    if (mCallCancelReceiver.receive(message) & 1) {
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);
        return true;
    }

    return false;
}

}  // namespace uking::ai
