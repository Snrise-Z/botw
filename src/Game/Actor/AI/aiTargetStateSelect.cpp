#include "Game/Actor/AI/aiTargetStateSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

TargetStateSelect::TargetStateSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

TargetStateSelect::~TargetStateSelect() = default;

bool TargetStateSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool TargetStateSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

bool TargetStateSelect::isChangeable() const {
    if (ksys::act::ai::Ai::isChangeable())
        return true;
    return getCurrentChild()->isChangeable();
}

bool TargetStateSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void TargetStateSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isEnemyTargetSwimming(mActor, 1.5f)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("対象泳ぎ", &pack);
    } else if (isEnemyTargetRiding(mActor)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("対象騎乗", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("対象通常", &pack);
    }
}

void TargetStateSelect::calc_() {
    const bool has_target = hasEnemyTarget(mActor);
    auto* child = getCurrentChild();

    if (has_target)
        child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");

    if (!child->isChangeable())
        return;

    if (!has_target) {
        setFailed();
        return;
    }

    if (isEnemyTargetSwimming(mActor, 1.5f)) {
        if (!isCurrentChild("対象泳ぎ")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("対象泳ぎ", &pack);
        }
    } else if (isEnemyTargetRiding(mActor)) {
        if (!isCurrentChild("対象騎乗")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("対象騎乗", &pack);
        }
    } else {
        if (!isCurrentChild("対象通常")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("対象通常", &pack);
        }
    }
}

void TargetStateSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void TargetStateSelect::loadParams_() {}

}  // namespace uking::ai
