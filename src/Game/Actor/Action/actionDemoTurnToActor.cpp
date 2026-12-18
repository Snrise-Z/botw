#include "Game/Actor/Action/actionDemoTurnToActor.h"

#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUniqueNameSearch.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"

namespace uking::action {

// NON_MATCHING: the compiler orders the delegate field stores differently and emits a redundant
// vtable store while destroying the search object; the logic and calls are identical.
void findActorByNameAndUniqueName(ksys::act::ai::ActionBase*, ksys::act::BaseProcLink* out_link,
                                  const sead::SafeString& actor_name,
                                  const sead::SafeString& unique_name) {
    auto* mgr = ksys::act::BaseProcMgr::instance();
    if (!mgr)
        return;

    if (unique_name.isEmpty()) {
        auto* proc = mgr->getProc(actor_name, ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
        if (!proc)
            return;
        if (!sead::IsDerivedFrom<ksys::act::Actor>(proc))
            return;
        out_link->acquire(proc, false);
        return;
    }

    sead::Delegate1<ksys::act::ActorUniqueNameSearch, ksys::act::BaseProc*> delegate;
    ksys::act::ActorUniqueNameSearch search(unique_name);
    delegate.bind(&search, &ksys::act::ActorUniqueNameSearch::search);
    mgr->forEachProc(actor_name, delegate, ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
    if (search.mLink.hasProc())
        *out_link = search.mLink;
}

DemoTurnToActor::DemoTurnToActor(const InitArg& arg) : TurnToActor(arg) {}

DemoTurnToActor::~DemoTurnToActor() = default;

bool DemoTurnToActor::init_(sead::Heap* heap) {
    return TurnToActor::init_(heap);
}

void DemoTurnToActor::enter_(ksys::act::ai::InlineParamPack* params) {
    TurnToActor::enter_(params);
}

void DemoTurnToActor::leave_() {
    TurnToActor::leave_();
}

void DemoTurnToActor::loadParams_() {
    TurnToActor::loadParams_();
    getDynamicParam(&mActorName_d, "ActorName");
    getDynamicParam(&mUniqueName_d, "UniqueName");
}

void DemoTurnToActor::calc_() {
    TurnToActor::calc_();
}

}  // namespace uking::action
