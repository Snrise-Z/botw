#include "Game/Actor/Player/Action/actionPlayerDestinationTurnRefActor.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadDelegate.h>

#include "Game/Actor/Player/actPlayer.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUniqueNameSearch.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProcMgr.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::action {

PlayerDestinationTurnRefActor::PlayerDestinationTurnRefActor(const InitArg& arg)
    : PlayerAction(arg) {
    mProcLink.reset();
}

PlayerDestinationTurnRefActor::~PlayerDestinationTurnRefActor() = default;

void PlayerDestinationTurnRefActor::enter_(ksys::act::ai::InlineParamPack* params) {
    PlayerAction::enter_(params);

    updateAnimation();

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;

    resolveRefActorLink();

    sead::Matrix34f ref_actor_mtx;
    getRefActorMtx(&ref_actor_mtx);
    const f32 ref_x = ref_actor_mtx.m[0][3];
    const f32 ref_z = ref_actor_mtx.m[2][3];
    const f32 dx = ref_x - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.x;
    const f32 dz = ref_z - static_cast<uking::act::Player*>(mActor)->mWaterFallBasePos.z;
    mDestinationYaw = sead::Mathf::atan2Idx(dx, dz);

    if (static_cast<uking::act::Player*>(mActor)->isRidingHorse())
        setFinished();
}

// NON_MATCHING: the delegate's vtable is stored before the search object is constructed rather
// than after, and the search object's destructor keeps a redundant vtable update. The operations
// are the same.
void PlayerDestinationTurnRefActor::resolveRefActorLink() {
    mProcLink.reset();
    mRefActorLink.reset();

    mProcLink = *ksys::act::getBaseProcLinkForActorOrDummy(mActor);
    if (!mProcLink.hasProc())
        return;

    mRefActorIndex = 0;

    ksys::map::Object* obj =
        ksys::act::findLinkReferenceObj(&mProcLink, "", mUniqName_d, &mRefActorIndex);
    if (obj) {
        ksys::act::ActorLinkConstDataAccess accessor;
        obj->getActorWithAccessor(accessor);
        if (accessor.hasProc())
            accessor.linkAcquire(&mRefActorLink);
        return;
    }

    if (mUniqName_d.isEmpty())
        return;

    auto* proc_mgr = ksys::act::BaseProcMgr::instance();
    if (!proc_mgr)
        return;

    sead::Delegate1<ksys::act::ActorUniqueNameSearch, ksys::act::BaseProc*> delegate;
    ksys::act::ActorUniqueNameSearch search(mUniqName_d);
    delegate.bind(&search, &ksys::act::ActorUniqueNameSearch::search);
    proc_mgr->forEachProc(delegate, ksys::act::BaseProcMgr::ProcFilter::Sleeping |
                                        ksys::act::BaseProcMgr::ProcFilter::Initializing |
                                        ksys::act::BaseProcMgr::ProcFilter::SkipAccessCheck);
    if (search.mLink.hasProc())
        mRefActorLink = search.mLink;
}

void PlayerDestinationTurnRefActor::getRefActorMtx(sead::Matrix34f* mtx) {
    if (mRefActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mRefActorLink, &accessor);
        *mtx = accessor.getActorMtx();
        return;
    }

    s32 index = mRefActorIndex;
    ksys::map::Object* obj = ksys::act::findLinkReferenceObj(&mProcLink, "", mUniqName_d, &index);
    if (obj)
        ksys::act::getMapObjectMtx(obj, mtx);
}

void PlayerDestinationTurnRefActor::updateAnimation() {
    const sead::SafeString& current_as = mActor->getASList()->getCurrentASName(0, 0);
    if (current_as != "DemoWait") {
        static_cast<uking::act::Player*>(mActor)->switchToAnimSequenceMaybe("DemoWait", true,
                                                                            -1.0f);
    }
}

void PlayerDestinationTurnRefActor::leave_() {}

void PlayerDestinationTurnRefActor::loadParams_() {
    getDynamicParam(&mUniqName_d, "UniqName");
}

void PlayerDestinationTurnRefActor::calc_() {
    if (static_cast<uking::act::Player*>(mActor)->setYawMtx(&mDestinationYaw, -1.0f, -1, -1)) {
        if (isAnimFinished())
            setFinished();
    }

    auto* player = static_cast<uking::act::Player*>(mActor);
    player->mWaterFallClimbSpeed.value = 0.0f;
    player->mWaterFallClimbSpeed.prev_value = 0.0f;
    static_cast<uking::act::Player*>(mActor)->actionCommon();
}

bool PlayerDestinationTurnRefActor::isChangeable() const {
    return false;
}

bool PlayerDestinationTurnRefActor::isAnimFinished() const {
    return true;
}

bool PlayerDestinationTurnRefActor::usesPartBind() const {
    return true;
}

}  // namespace uking::action
