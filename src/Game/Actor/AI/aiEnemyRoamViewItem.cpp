#include "Game/Actor/AI/aiEnemyRoamViewItem.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyRoamViewItem::EnemyRoamViewItem(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRoamViewItem::~EnemyRoamViewItem() = default;

bool EnemyRoamViewItem::isFailed() const {
    if (!isCurrentChild("行動"))
        return false;
    return getCurrentChild()->isFailed();
}

bool EnemyRoamViewItem::isFinished() const {
    if (!isCurrentChild("行動"))
        return false;
    return getCurrentChild()->isFinished();
}

bool EnemyRoamViewItem::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyRoamViewItem::enter_(ksys::act::ai::InlineParamPack* params) {
    if (*mIsChanged_d) {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(*mTargetActor_d, "TargetActor", -1);
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("変化感知", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(*mTargetActor_d, "TargetActor", -1);
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("行動", &pack);
    }
}

void EnemyRoamViewItem::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("変化感知"))
            return;

        ksys::act::ai::InlineParamPack pack;
        pack.addActor(*mTargetActor_d, "TargetActor", -1);
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("行動", &pack);
    } else {
        child->isChangeable();
    }
}

void EnemyRoamViewItem::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyRoamViewItem::loadParams_() {
    getDynamicParam(&mIsChanged_d, "IsChanged");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
