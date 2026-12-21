#include "Game/Actor/AI/aiStalEnemyBlownOff.h"

#include "Game/Actor/AI/aiStalEnemyUnit.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

StalEnemyBlownOff::StalEnemyBlownOff(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

StalEnemyBlownOff::~StalEnemyBlownOff() = default;

bool StalEnemyBlownOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StalEnemyBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();

    // Bits 1 to 3 of the flag byte are shared with the other Stal enemy actions; the meaning of
    // each of them is not known yet. If any of them is set the enemy is simply blown off.
    auto* unit = uking::act::getStalEnemyUnitAITreeVar_0(actor);
    if (!unit || (unit->mFlags & 0xe) != 0) {
        changeChild("ふっとび", nullptr);
        return;
    }

    // A weak point hit (damage flag bit 0) of reaction type 3 counts as a headshot, as long as
    // the Stal head part is still present.
    auto* damage_mgr = uking::act::getDamageMgrDerived(actor);
    if (damage_mgr && damage_mgr->getReactionType() == 3 && damage_mgr->checkDamageFlags(0) &&
        uking::act::isStalHeadActorPresent(actor)) {
        changeChild("ヘッドショット", nullptr);
        return;
    }

    changeChild("ふっとび", nullptr);
}

void StalEnemyBlownOff::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (getCurrentChild()->isFinished()) {
            setFinished();
            return;
        }

        if (getCurrentChild()->isFailed())
            setFailed();
    }
}

void StalEnemyBlownOff::leave_() {
    ksys::act::ai::Ai::leave_();
}

void StalEnemyBlownOff::loadParams_() {
    getStaticParam(&mDrownDepth_s, "DrownDepth");
}

bool StalEnemyBlownOff::isFailed() const {
    if (mFlags.isOn(Flag::Failed))
        return true;
    return getCurrentChild()->isFailed();
}

bool StalEnemyBlownOff::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
