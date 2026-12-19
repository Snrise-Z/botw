#include "Game/Actor/AI/aiDragonFireRoot.h"

#include <math/seadMatrix.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actDragonChallengeMgr.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/XLink/xlinkActorEffects.h"

namespace uking::ai {

DragonFireRoot::DragonFireRoot(const InitArg& arg) : DragonRoot(arg) {}

DragonFireRoot::~DragonFireRoot() {
    if (act::DragonChallengeMgr::instance()) {
        if (act::DragonChallengeMgr::instance()->decRefAndFadeHornXLinks() == 1) {
            ksys::gdt::setFlag_BalladOfHeroRito_Dragon_Passing(false, false);
            if (act::DragonChallengeMgr::instance())
                act::DragonChallengeMgr::instance()->setAllStateFlags(false);
        }
    }
}

bool DragonFireRoot::init_(sead::Heap* heap) {
    if (!DragonRoot::init_(heap))
        return false;

    registerDragonToChallengeMgr(this);
    return true;
}

void DragonFireRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    DragonRoot::enter_(params);

    if (!act::DragonChallengeMgr::instance())
        return;

    auto* holder = getDragonFireEffectHolderActor(this);
    if (!holder)
        return;

    // Bit 9 of the effects' flags: its meaning is not known yet, but the Zora's Domain waterfall
    // AI sets it in the same way when it starts driving an actor's effects itself.
    if (auto* xlink = holder->getXLink())
        xlink->mFlags |= 0x200;

    act::DragonChallengeMgr::instance()->mActor = holder;
    act::DragonChallengeMgr::instance()->mProcLink.acquire(holder, false);
}

void DragonFireRoot::leave_() {
    DragonRoot::leave_();
}

void DragonFireRoot::loadParams_() {
    DragonRoot::loadParams_();
}

void DragonFireRoot::calc_() {
    DragonRoot::calc_();

    if (isCurrentChild("停止"))
        changeChild("帰還", nullptr);

    updateDragonChallengeEffects(this);
}

void DragonFireRoot::updateNearPlayerEffects() {
    DragonRoot::updateNearPlayerEffects();
}

void DragonFireRoot::createElementBall(const sead::Vector3f& pos) {
    ksys::act::InstParamPack params;
    params->addPosition(pos);
    ksys::act::ActorCreator::instance()->requestCreateActor(
        "DragonFlameBall", ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), nullptr,
        &params, nullptr, 2);
}

bool DragonFireRoot::isDropReadyMaybe() {
    if (act::DragonChallengeMgr::instance() &&
        act::DragonChallengeMgr::instance()->testStateFlag(0) &&
        act::DragonChallengeMgr::instance()->isDropWaitActive()) {
        if (!act::DragonChallengeMgr::instance()->updateDropWaitTimer())
            return false;
        if (!DragonRoot::isDropReadyMaybe())
            return false;

        act::DragonChallengeMgr::instance()->clearDropWait();
        return true;
    }

    return DragonRoot::isDropReadyMaybe();
}

void DragonFireRoot::calcHeadDemoCameraPos(sead::Vector3f& camera_pos, sead::Vector3f& view_pos) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    sead::Matrix34f mtx;
    if (!enemy->getBoneWorldMatrix(&mtx, "Head"))
        return;

    // Offsets in the Head bone's space. The camera is placed 40 units away at an angle of 38
    // degrees and 13 units above the head (40 * cos(38 deg), 13, 40 * sin(38 deg)); it looks at a
    // point two units above and one unit in front of the head.
    camera_pos.setMul(mtx, sead::Vector3f(31.520432f, 13.0f, 24.626461f));
    view_pos.setMul(mtx, sead::Vector3f(0.0f, 2.0f, 1.0f));
}

}  // namespace uking::ai
