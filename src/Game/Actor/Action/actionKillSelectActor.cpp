#include "Game/Actor/Action/actionKillSelectActor.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Event/evtManager.h"
#include "KingSystem/Map/mapObjectLinkTag.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::action {

KillSelectActor::KillSelectActor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

KillSelectActor::~KillSelectActor() = default;

bool KillSelectActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void KillSelectActor::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void KillSelectActor::leave_() {
    ksys::act::ai::Action::leave_();
}

void KillSelectActor::loadParams_() {
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

void KillSelectActor::calc_() {
    if (mActorName_d.isEmpty()) {
        setFailed();
        return;
    }

    auto* placement_mgr = ksys::map::PlacementMgr::instance();
    if (!placement_mgr || !placement_mgr->mPlacementActors) {
        setFailed();
        return;
    }

    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    const auto filters = ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                         ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck;

    sead::CriticalSection* cs = proc_mgr->lockProcMap();
    for (auto* proc = proc_mgr->getNextProc(cs, nullptr, filters); proc != nullptr;
         proc = proc_mgr->getNextProc(cs, proc, filters)) {
        if (sead::DynamicCast<ksys::map::LinkTag>(proc) != nullptr)
            continue;

        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;

        if (actor->getName() != mActorName_d)
            continue;

        if (!mUniqueName_d.isEmpty() && mUniqueName_d != actor->getUniqueName())
            continue;

        ksys::evt::Manager::instance()->setActorBeingDeletedOnContexts(actor);
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        if (actor->getXLink() != nullptr)
            actor->getXLink()->resetELinkEvents();
    }
    proc_mgr->unlockProcMap();

    setFinished();
}

}  // namespace uking::action
