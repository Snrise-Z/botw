#include "Game/Actor/Action/actionDemoVisibleOn.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

DemoVisibleOn::DemoVisibleOn(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoVisibleOn::~DemoVisibleOn() = default;

bool DemoVisibleOn::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

bool DemoVisibleOn::oneShot_() {
    auto* actor = mActor;
    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);

    if (!ksys::evt::Manager::instance()->isActiveEventTimeline()) {
        if (auto* xlink = actor->getXLink()) {
            xlink->toggle(1);
            xlink->mFlags |= u32(ksys::xlink::ActorEffects::Flag::SyncedWithWearer);
        }
    }

    if (auto* physics = getActor()->getPhysics()) {
        physics->disableDrawIfClothSet();
        physics->setClothVisibilitySetting(1);
    }

    getActor()->setFlag(ksys::act::Actor::ActorFlag::IsSheathed, false);
    return true;
}

void DemoVisibleOn::loadParams_() {}

}  // namespace uking::action
