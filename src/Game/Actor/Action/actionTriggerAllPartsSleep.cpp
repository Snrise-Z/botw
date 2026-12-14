#include "Game/Actor/Action/actionTriggerAllPartsSleep.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

TriggerAllPartsSleep::TriggerAllPartsSleep(const InitArg& arg) : ksys::act::ai::Action(arg) {}

TriggerAllPartsSleep::~TriggerAllPartsSleep() = default;

bool TriggerAllPartsSleep::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void TriggerAllPartsSleep::loadParams_() {}

// NON_MATCHING: the loop iterator and the sentinel are assigned to the opposite registers; the
// logic and instruction count are identical.
bool TriggerAllPartsSleep::oneShot_() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return true;

    for (auto& entry : *enemy->getPartsActorList()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&entry->mLink, &accessor);
        accessor.sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    return true;
}

}  // namespace uking::action
