#include "Game/Actor/Action/actionEventCreateParaShawlSetToPlayer.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcHeapMgr.h"

namespace uking::action {

EventCreateParaShawlSetToPlayer::EventCreateParaShawlSetToPlayer(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

EventCreateParaShawlSetToPlayer::~EventCreateParaShawlSetToPlayer() = default;

bool EventCreateParaShawlSetToPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void EventCreateParaShawlSetToPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* heap_mgr = ksys::act::BaseProcHeapMgr::instance();
    if (!heap_mgr)
        return setFailed();

    auto* heap = heap_mgr->getHeap();
    if (!heap)
        return setFailed();

    auto* creator = ksys::act::ActorCreator::instance();
    if (!creator)
        return setFailed();

    sead::FixedSafeString<64> name;
    switch (*mParaShawlType_d) {
    case 0:
        name = "PlayerStole";
        break;
    case 1:
        name = "PlayerStole2";
        break;
    case 2:
        name = "PlayerStole2_Rental";
        break;
    default:
        return setFailed();
    }

    creator->requestCreateActor(name.cstr(), heap, &mHandle, nullptr, nullptr, 2);
}

void EventCreateParaShawlSetToPlayer::leave_() {
    ksys::act::ai::Action::leave_();
}

void EventCreateParaShawlSetToPlayer::loadParams_() {
    getDynamicParam(&mParaShawlType_d, "ParaShawlType");
}

void EventCreateParaShawlSetToPlayer::calc_() {
    ksys::act::ai::Action::calc_();

    if (isFinished() || isFailed())
        return;

    if (!mHandle.isAllocatedOrFailed()) {
        setFailed();
        return;
    }

    if (!mHandle.isProcReady()) {
        if (mHandle.hasProcCreationFailed()) {
            mHandle.deleteProcIfFailed();
            setFailed();
        }
        return;
    }

    auto* proc = mHandle.getProc();
    if (sead::IsDerivedFrom<ksys::act::Actor>(proc)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        uking::act::PlayerInfo::getPlayerMaybe(&accessor);
        if (accessor.hasProc()) {
            auto* created = mHandle.releaseAndWakeProc();
            if (sead::IsDerivedFrom<ksys::act::Actor>(created)) {
                created->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
                setFinished();
                return;
            }
        }
    }

    mHandle.deleteProc();
    setFailed();
}

}  // namespace uking::action
