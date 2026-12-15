#include "Game/Actor/AI/aiEnemyTargetGearSelect.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::ai {

EnemyTargetGearSelect::EnemyTargetGearSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyTargetGearSelect::~EnemyTargetGearSelect() = default;

bool EnemyTargetGearSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: codegen only. The original materialises the gear level in a stack slot before
// comparing it with the threshold; the compiler keeps it in a register here. The control flow,
// the calls and the comparison are otherwise identical.
void EnemyTargetGearSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    s32 gear = 0;
    if (auto* link = uking::ai::getEnemyTargetLink(mActor)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        gear = accessor.getGear();
    }

    if (*mGearThreashold_s > gear)
        changeChild("対象低速ギア", params);
    else
        changeChild("対象高速ギア", params);
}

// NON_MATCHING: codegen only. Same gear-level stack slot as enter_.
void EnemyTargetGearSelect::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed() || !child->isChangeable())
        return;
    if (!*mIsSelectEveryFrame_s)
        return;

    s32 gear = 0;
    if (auto* link = uking::ai::getEnemyTargetLink(mActor)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        gear = accessor.getGear();
    }

    if (*mGearThreashold_s > gear) {
        if (isCurrentChild("対象高速ギア"))
            changeChild("対象低速ギア");
    } else {
        if (isCurrentChild("対象低速ギア"))
            changeChild("対象高速ギア");
    }
}

void EnemyTargetGearSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void EnemyTargetGearSelect::loadParams_() {
    getStaticParam(&mGearThreashold_s, "GearThreashold");
    getStaticParam(&mIsSelectEveryFrame_s, "IsSelectEveryFrame");
}

bool EnemyTargetGearSelect::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool EnemyTargetGearSelect::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
