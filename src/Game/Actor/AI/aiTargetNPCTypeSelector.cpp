#include "Game/Actor/AI/aiTargetNPCTypeSelector.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetNPCTypeSelector::TargetNPCTypeSelector(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetNPCTypeSelector::~TargetNPCTypeSelector() = default;

bool TargetNPCTypeSelector::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetNPCTypeSelector::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* link = getEnemyTargetLink(mActor);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
    if (link && uking::act::isWarriorNpcLinkMaybe(link))
        changeChild("戦士", &pack);
    else
        changeChild("一般", &pack);
}

void TargetNPCTypeSelector::calc_() {
    if (getCurrentChild()->isChangeable()) {
        const bool is_warrior_child = isCurrentChild("戦士");
        auto* link = getEnemyTargetLink(mActor);
        if (is_warrior_child) {
            if (!link || !uking::act::isWarriorNpcLinkMaybe(link)) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
                changeChild("一般", &pack);
            }
        } else if (link && uking::act::isWarriorNpcLinkMaybe(link)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("戦士", &pack);
        }
    }

    getCurrentChild()->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
}

void TargetNPCTypeSelector::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetNPCTypeSelector::loadParams_() {}

bool TargetNPCTypeSelector::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool TargetNPCTypeSelector::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool TargetNPCTypeSelector::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
