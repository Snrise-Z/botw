#include "Game/Actor/AI/aiAssassinBossAttackSeq.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

AssassinBossAttackSeq::AssassinBossAttackSeq(const InitArg& arg) : SeqTwoAction(arg) {}

AssassinBossAttackSeq::~AssassinBossAttackSeq() = default;

bool AssassinBossAttackSeq::init_(sead::Heap* heap) {
    return SeqTwoAction::init_(heap);
}

void AssassinBossAttackSeq::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = mActor;
    if (areAllNumberedPartActorsAwake(actor, "IronBall", 2) ||
        areAllNumberedPartActorsAwake(actor, "SpareBall", 1)) {
        changeChild("後行動", params);
    } else {
        SeqTwoAction::enter_(params);
    }
}

void AssassinBossAttackSeq::calc_() {
    SeqTwoAction::calc_();
}

// NON_MATCHING: the return paths are laid out differently, producing one extra branch.
bool AssassinBossAttackSeq::areAllNumberedPartActorsAwake(ksys::act::Actor* actor,
                                                          const sead::SafeString& name, s32 count) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(actor);
    if (!enemy)
        return true;

    sead::FixedSafeString<32> actor_name;
    ksys::act::ActorLinkConstDataAccess accessor;
    for (s32 i = 0; i < count; ++i) {
        actor_name.format("%s%d", name.cstr(), i);
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), actor_name);
        ksys::act::acquireActor(&link, &accessor);
        if (accessor.isStateSleep() || !accessor.checkFlag2(25))
            return false;
    }
    return true;
}

void AssassinBossAttackSeq::leave_() {
    SeqTwoAction::leave_();
}

void AssassinBossAttackSeq::loadParams_() {
    SeqTwoAction::loadParams_();
}

}  // namespace uking::ai
