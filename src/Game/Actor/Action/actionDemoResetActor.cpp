#include "Game/Actor/Action/actionDemoResetActor.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace uking::action {

DemoResetActor::DemoResetActor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DemoResetActor::~DemoResetActor() = default;

bool DemoResetActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DemoResetActor::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
}

bool DemoResetActor::oneShot_() {
    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    sead::CriticalSection* cs = proc_mgr->lockProcMap();
    for (auto* proc = proc_mgr->getNextProc(cs, nullptr, ksys::act::BaseProcMgr::ProcFilters{});
         proc != nullptr; proc = proc_mgr->getNextProc(cs, proc, {})) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        if (actor->getName() != mActorName_d)
            continue;

        // 2 selects the "become pre-actor" mode; 10 is the delete reason passed on to the actor.
        actor->becomePreActor(2, static_cast<ksys::act::BaseProc::DeleteReason>(10));
    }
    proc_mgr->unlockProcMap();

    return true;
}

}  // namespace uking::action
