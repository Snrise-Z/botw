#include "Game/Actor/AI/aiWaitPartsSleep.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WaitPartsSleep::WaitPartsSleep(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WaitPartsSleep::~WaitPartsSleep() = default;

bool WaitPartsSleep::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WaitPartsSleep::enter_(ksys::act::ai::InlineParamPack* params) {
    changeChild("行動", params);
}

// NON_MATCHING: pure codegen difference. The vtable pointer of the child is reloaded at different
// points around the conditional branches and the head and sentinel of the parts list iteration are
// assigned to the opposite registers; the calls, their order and the results are identical.
void WaitPartsSleep::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            child->setFailed();
        return;
    }

    if (!child->isChangeable())
        return;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        // Keep waiting while one of the parts actors is still being calculated.
        ksys::act::ActorLinkConstDataAccess accessor;
        for (auto& entry : *enemy->getPartsActorList()) {
            ksys::act::acquireActor(&entry->mLink, &accessor);
            if (accessor.isStateCalc())
                return;
        }
    }

    setFinished();
}

void WaitPartsSleep::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WaitPartsSleep::loadParams_() {}

}  // namespace uking::ai
