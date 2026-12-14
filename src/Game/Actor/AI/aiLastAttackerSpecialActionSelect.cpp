#include "Game/Actor/AI/aiLastAttackerSpecialActionSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

LastAttackerSpecialActionSelect::LastAttackerSpecialActionSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

LastAttackerSpecialActionSelect::~LastAttackerSpecialActionSelect() = default;

bool LastAttackerSpecialActionSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void LastAttackerSpecialActionSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        if (uking::act::isInEnemyRaceEscapeAttackedActorType(mActor, &enemy->mInterestTargetLink)) {
            changeChild("特殊相手", params);
        } else if (*mIsAngerActorSpecial_s) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&enemy->mInterestTargetLink, &accessor);
            if (uking::act::Enemy::testEnemyFlagsMaybe(accessor, 0x40))
                changeChild("特殊相手", params);
            else
                changeChild("通常相手", params);
        } else {
            changeChild("通常相手", params);
        }
    } else {
        changeChild("通常相手", params);
    }
}

void LastAttackerSpecialActionSelect::calc_() {}

void LastAttackerSpecialActionSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool LastAttackerSpecialActionSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool LastAttackerSpecialActionSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void LastAttackerSpecialActionSelect::loadParams_() {
    getStaticParam(&mIsAngerActorSpecial_s, "IsAngerActorSpecial");
}

}  // namespace uking::ai
