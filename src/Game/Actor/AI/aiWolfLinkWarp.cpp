#include "Game/Actor/AI/aiWolfLinkWarp.h"

#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actWolfLinkMgr.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWolfLink.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physHavokAI.h"
#include "KingSystem/Physics/NavMesh/physNavMeshAreaSearchQuery.h"
#include "KingSystem/Physics/System/physRayCastForRequest.h"

namespace uking::ai {

WolfLinkWarp::WolfLinkWarp(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WolfLinkWarp::~WolfLinkWarp() {
    releaseQueries();
}

void WolfLinkWarp::releaseQueries() {
    if (mAreaQuery) {
        ksys::phys::HavokAI::instance()->destroyQuery(mAreaQuery);
        mAreaQuery = nullptr;
    }
    if (mGroundRay) {
        mGroundRay->release();
        mGroundRay = nullptr;
    }
}

bool WolfLinkWarp::init_(sead::Heap* heap) {
    mWolfLink = sead::DynamicCast<act::WolfLink>(mActor);
    return mWolfLink != nullptr;
}

// NON_MATCHING: The timer index and both destination selection masks are constant-folded.
void WolfLinkWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    mTransitTimer.reset(*mTransitFrames_s);
    mFailTimer.reset(static_cast<f32>(*mFramesUntilFail_s));
    mWarpFlags.makeAllZero();
    mWarpFlags.set(Flag::SelectDestination);
    if (!(mWolfLink->getTimerValue(10) <= sead::Mathf::epsilon()))
        mWarpFlags.set(Flag::UseRespawnPos);

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(act::PlayerInfo::getSomeProcLink(), "LeaderActor", -1);
    changeChild("ワープ前", &pack);
}

void WolfLinkWarp::calc_() {
    if (isFinished() || isFailed())
        return;

    if (isCurrentChild("ワープ前")) {
        if (*mWarpType_d != 4) {
            if (act::cannotUseWolfLinkAmiibo()) {
                setFailed();
                return;
            }
            mFailTimer.update();
            if (mFailTimer.value <= sead::Mathf::epsilon()) {
                setFailed();
                return;
            }
        }
        updatePreWarp();
    } else if (isCurrentChild("ワープ開始")) {
        updateWarpStart();
    } else if (isCurrentChild("ワープ")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::Invisible);
            changeChild("ワープ後");
        }
    } else if (isCurrentChild("ワープ後")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            setFinished();
    }
}

// NON_MATCHING: The unregister tests use constant masks and the player's position isn't spilled.
void WolfLinkWarp::updateWarpStart() {
    auto* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    mTransitTimer.update();
    if (!(mTransitTimer.value <= sead::Mathf::epsilon()))
        return;

    if (mWarpFlags.isOn(Flag::Unregister)) {
        if (mWarpFlags.isOff(Flag::Unregistered)) {
            auto* mgr = WolfLinkMgr::instance();
            if (mgr && mgr->saveAndUnregisterWolfLink(mWolfLink, false)) {
                ui::showInfoOverlay(0x28);
                mWarpFlags.set(Flag::Unregistered);
            }
        }
        if (mWarpFlags.isOn(Flag::Unregistered))
            setFinished();
        return;
    }

    ksys::act::ai::InlineParamPack params;
    if (*mWarpType_d != 4 && act::cannotUseWolfLinkAmiibo()) {
        params.addVec3(mActor->getMtx().getTranslation(), "TargetPos", -1);
        params.addVec3(mActor->getMtx().getBase(2), "TargetFoward", -1);
    } else {
        auto dir = act::getPlayerPosition() - mWarpPos;
        dir.y = 0.0f;
        dir.normalize();
        params.addVec3(mWarpPos, "TargetPos", -1);
        params.addVec3(dir, "TargetFoward", -1);
    }
    changeChild("ワープ", &params);
}

void WolfLinkWarp::leave_() {
    releaseQueries();
    mWarpFlags.makeAllZero();
    mWolfLink->resetTimer(10);
}

void WolfLinkWarp::loadParams_() {
    getStaticParam(&mNumCalcPerFrame_s, "NumCalcPerFrame");
    getStaticParam(&mFramesUntilFail_s, "FramesUntilFail");
    getStaticParam(&mTransitFrames_s, "TransitFrames");
    getStaticParam(&mWarpFromPlayerOffset_s, "WarpFromPlayerOffset");
    getStaticParam(&mInitialAngle_s, "InitialAngle");
    getStaticParam(&mAreaSearchRadius_s, "AreaSearchRadius");
    getStaticParam(&mAreaSearchCharacterRadius_s, "AreaSearchCharacterRadius");
    getStaticParam(&mAreaThreshold_s, "AreaThreshold");
    getDynamicParam(&mWarpType_d, "WarpType");
}

}  // namespace uking::ai
