#include "Game/Actor/Event/Action/actionEventOffWaitRevivalAction.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/ActorSystem/actTag.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapPlacementActors.h"
#include "KingSystem/Map/mapPlacementMgr.h"

namespace uking::action {

EventOffWaitRevivalAction::EventOffWaitRevivalAction(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventOffWaitRevivalAction::~EventOffWaitRevivalAction() = default;

bool EventOffWaitRevivalAction::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventOffWaitRevivalAction::enter_(ksys::act::ai::InlineParamPack* params) {
    mStep = Step::DeleteMarkedActors;
    mFlags.makeAllZero();
    mCounter = 0;
}

void EventOffWaitRevivalAction::loadParams_() {}

bool EventOffWaitRevivalAction::deleteMarkedActors() {
    auto* mgr = ksys::act::BaseProcMgr::instance();
    auto procs = mgr->getProcs(ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                               ksys::act::BaseProcMgr::ProcFilter::Initializing |
                               ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);

    bool any_deleted = false;
    while (auto* proc = procs.next()) {
        auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
        if (!actor)
            continue;
        if (!actor->getDrawDistanceFlags().isOnBit(1))
            continue;

        auto* map_object = actor->getMapObject();
        if (map_object)
            map_object->getFlags0().set(ksys::map::Object::Flag0::ActorCreated);
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Revival);
        any_deleted = true;
    }

    return any_deleted;
}

// NON_MATCHING: the compiler merges the two return paths around the iterator's unlock instead of
// duplicating the unlock like the original does. The returned value is the same.
bool EventOffWaitRevivalAction::hasMarkedActorsPendingDelete() {
    auto* mgr = ksys::act::BaseProcMgr::instance();
    auto procs = mgr->getProcs(ksys::act::BaseProcMgr::ProcFilter::DeletedOrDeleting |
                               ksys::act::BaseProcMgr::ProcFilter::Deleting);

    while (auto* proc = procs.next()) {
        if (proc->isDeletedOrDeleting()) {
            auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
            if (actor && actor->getDrawDistanceFlags().isOnBit(1))
                return true;
        }
    }

    return false;
}

// NON_MATCHING: the constant string operand of the name comparison is materialised as a
// temporary object and the byte comparison loop is unrolled differently. The same names are
// matched and the same flags are reset.
void EventOffWaitRevivalAction::resetAirOctaPlacementFlags() {
    auto* mgr = ksys::map::PlacementMgr::instance();
    if (!mgr)
        return;

    auto* placement_actors = mgr->mPlacementActors;
    if (!placement_actors)
        return;

    placement_actors->mLock.readLock();

    const s32 num_groups = placement_actors->getNumGroups();
    for (s32 group = 0; group < num_groups; ++group) {
        const int num_objs = placement_actors->getNumObjs(group);
        for (int idx = 0; idx < num_objs; ++idx) {
            auto* obj = placement_actors->getObj(group, idx);
            const sead::SafeString name(obj->getUnitConfigName());
            if (ksys::act::isAirOctaPlatform(name) || ksys::act::isAirOctaWoodPlatformDlc(name) ||
                ksys::act::hasTag(name, ksys::act::tags::AirOcta) || name == "AirOcta_Tag") {
                obj->getFlags0().reset(ksys::map::Object::Flag0::TraverseFlags);
            }
        }
    }

    placement_actors->mLock.readUnlock();
}

// NON_MATCHING: the constant flag masks are folded into immediate bit tests and plain ORs where
// the original materialises each mask with a shift, and the compiler lays the return blocks out
// differently. The checks and side effects are identical.
void EventOffWaitRevivalAction::calc_() {
    if (mFlags.isOn(Flag::ResetDone)) {
        auto* placement_mgr = ksys::map::PlacementMgr::instance();
        if (placement_mgr &&
            placement_mgr->mFlags.isOff(ksys::map::PlacementMgr::MgrFlag::TraverseInProgress))
            setFinished();
        return;
    }

    if (mStep == Step::WaitForDelete) {
        if (!hasMarkedActorsPendingDelete() || ++mCounter >= 0x259) {
            resetAirOctaPlacementFlags();
            mStep = Step::ResetPlacementFlags;
        }
    } else if (mStep == Step::DeleteMarkedActors) {
        if (deleteMarkedActors()) {
            mCounter = 0;
            mStep = Step::WaitForDelete;
        } else {
            mStep = Step::ResetPlacementFlags;
        }
    }

    auto* mgr = ksys::gdt::Manager::instance();
    if (!mgr)
        return;

    if (mFlags.isOn(Flag::ResetRequested)) {
        if (mStep != Step::ResetPlacementFlags)
            return;
        if (mgr->mResetFlags.isOn(ksys::gdt::Manager::ResetFlag::ResetOnBloodMoon))
            return;

        auto* placement_mgr = ksys::map::PlacementMgr::instance();
        if (!placement_mgr)
            return;

        placement_mgr->mFlags.set(ksys::map::PlacementMgr::MgrFlag::TraverseRequested);
        mFlags.set(Flag::ResetDone);
    } else {
        if (!mgr->mResetFlags.isZero())
            return;

        mgr->mBitFlags.set(ksys::gdt::Manager::BitFlag::RequestResetFlags);
        mgr->mResetFlags.set(ksys::gdt::Manager::ResetFlag::ResetOnBloodMoon);
        mFlags.set(Flag::ResetRequested);
    }
}

}  // namespace uking::action
