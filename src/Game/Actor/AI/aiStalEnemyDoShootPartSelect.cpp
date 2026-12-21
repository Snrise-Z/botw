#include "Game/Actor/AI/aiStalEnemyDoShootPartSelect.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/actActorUtil.h"

namespace uking::ai {

StalEnemyDoShootPartSelect::StalEnemyDoShootPartSelect(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

StalEnemyDoShootPartSelect::~StalEnemyDoShootPartSelect() = default;

bool StalEnemyDoShootPartSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StalEnemyDoShootPartSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 roll = (sead::GlobalRandom::instance()->getU32() & 0x7fffffff) % 100;

    if (roll < *mShootRate_s && uking::act::hasStalArmOrRibParts(getActor()))
        changeChild("パーツ投げ", params);
    else
        changeChild("通常", params);
}

// NON_MATCHING: pure codegen difference. The child's vtable pointer is reloaded from the object
// for each of the virtual calls, while the original reuses the pointer it loaded before the
// branch that leads to the second isFinished()/isFailed() pair. The calls, the branches taken
// and the values compared are identical.
void StalEnemyDoShootPartSelect::calc_() {
    auto* child = getCurrentChild();

    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        if (child->isFailed())
            setFailed();
    } else if (child->isChangeable()) {
        // Nothing to do until the child finishes or fails.
    }
}

void StalEnemyDoShootPartSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

void StalEnemyDoShootPartSelect::loadParams_() {
    getStaticParam(&mShootRate_s, "ShootRate");
}

}  // namespace uking::ai
