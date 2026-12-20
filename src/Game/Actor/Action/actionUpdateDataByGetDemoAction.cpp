#include "Game/Actor/Action/actionUpdateDataByGetDemoAction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::action {

UpdateDataByGetDemoAction::UpdateDataByGetDemoAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

UpdateDataByGetDemoAction::~UpdateDataByGetDemoAction() = default;

bool UpdateDataByGetDemoAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void UpdateDataByGetDemoAction::loadParams_() {}

bool UpdateDataByGetDemoAction::oneShot_() {
    if (auto* parent = sead::DynamicCast<ksys::act::Actor>(mActor->getConnectedCalcParent())) {
        if (ksys::act::hasTag(parent, ksys::act::tags::Unk_0x4abb738e)) {
            ksys::act::callGetDemoHandler2(parent, mActor, mActor->getName());
            return true;
        }
    }

    ksys::act::callGetDemoHandler(mActor, mActor->getName());
    return true;
}

}  // namespace uking::action
