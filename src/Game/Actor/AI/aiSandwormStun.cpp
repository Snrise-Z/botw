#include "Game/Actor/AI/aiSandwormStun.h"

#include "Game/Actor/AI/aiIsSameActorLinkAsFilterTargetFilter.h"
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::ai {

SandwormStun::SandwormStun(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SandwormStun::~SandwormStun() = default;

bool SandwormStun::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SandwormStun::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("気絶", nullptr);
}

void SandwormStun::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("気絶"))
            changeChild("復帰", nullptr);
        else
            setFinished();
    }
}

// NON_MATCHING: the address of the filter object is recomputed from the stack pointer for the
// destructor call in the original, whereas our build keeps it in a register and lays out the
// tail block earlier; the logic is identical.
void SandwormStun::leave_() {
    auto* awareness = getActor()->getAwareness();
    if (!awareness) {
        resetEnemyTarget(getActor());
        return;
    }

    // Only reset the target if the worm is not currently seeing it.
    IsSameActorLinkAsFilterTargetFilter filter(getEnemyTargetLink(getActor()));
    if (!awareness->mSightSensor ||
        !awareness->mSightSensor->getSourcePool().getNextSource(&filter)) {
        resetEnemyTarget(getActor());
    }
}

void SandwormStun::loadParams_() {}

}  // namespace uking::ai
