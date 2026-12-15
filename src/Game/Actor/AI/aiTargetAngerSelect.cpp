#include "Game/Actor/AI/aiTargetAngerSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

TargetAngerSelect::TargetAngerSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetAngerSelect::~TargetAngerSelect() = default;

bool TargetAngerSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetAngerSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* link = getEnemyTargetLink(mActor);
    if (!link) {
        changeChild("通常", params);
        return;
    }

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    if (uking::act::Enemy::testEnemyFlagsMaybe(accessor, 0x40))
        changeChild("対象怒り", params);
    else
        changeChild("通常", params);
}

void TargetAngerSelect::calc_() {
    bool is_anger_target = false;
    if (auto* link = getEnemyTargetLink(mActor)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        is_anger_target = uking::act::Enemy::testEnemyFlagsMaybe(accessor, 0x40);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("怒り移行"))
            changeChild("対象怒り");
    } else if (child->isChangeable()) {
        // The original re-evaluates the current child's changeability before switching.
        if (!getCurrentChild()->isChangeable())
            return;

        if (isCurrentChild("通常")) {
            if (is_anger_target)
                changeChild("怒り移行");
        } else if (!is_anger_target) {
            changeChild("通常");
        }
    }
}

void TargetAngerSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetAngerSelect::loadParams_() {}

bool TargetAngerSelect::isFailed() const {
    if (isCurrentChild("怒り移行"))
        return false;
    return getCurrentChild()->isFailed();
}

bool TargetAngerSelect::isFinished() const {
    if (isCurrentChild("怒り移行"))
        return false;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
