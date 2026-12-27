#include "Game/Actor/AI/aiSwimEnemyRoam.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actOnGroundContact.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/VFR.h"

namespace uking::ai {

SwimEnemyRoam::SwimEnemyRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SwimEnemyRoam::~SwimEnemyRoam() = default;

void SwimEnemyRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);
    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    if (act::isBlownOffDamageType(mActor) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::InBattle) ||
        testRootAiFlag2(ksys::act::ai::RootAiFlag2::Reacting)) {
        changeToRoam();
    } else {
        changeToWanderPrepareChild();
    }
}

void SwimEnemyRoam::changeToRoam() {
    mRoamAngle = 0.0f;
    mRoamStartMtx = mActor->getMtx();

    ksys::act::ai::InlineParamPack pack;
    sead::Vector3f target;
    calcRoamPos(&target);
    pack.addVec3(target, "TargetPos", -1);
    changeChild("徘徊", &pack);
}

// NON_MATCHING: Only the register holding the home X coordinate differs in the distance test.
void SwimEnemyRoam::changeToWanderPrepareChild() {
    mActor->getMtx().getTranslation(mPreparePos);
    mRoamCenter = mPreparePos;
    sead::Vector3f forward;
    mActor->getMtx().getBase(forward, 2);
    forward.y = 0.0f;
    forward.normalize();
    mPreparePos += forward * *mRoamZRadius_s;

    sead::Vector3f home;
    mActor->getHomePos(&home);
    const auto delta = mPreparePos - home;
    if (sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z) > *mRoamZRadius_s) {
        mPreparePos = forward * *mRoamZRadius_s + home;
        mRoamCenter = home;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mPreparePos, "TargetPos", -1);
    changeChild("徘徊準備", &pack);
}

void SwimEnemyRoam::calc_() {
    auto* child = getCurrentChild();
    if ((child->isFinished() || child->isFailed()) && isCurrentChild("徘徊準備")) {
        changeToRoam();
        return;
    }

    if (isCurrentChild("徘徊")) {
        sead::Vector3f target;
        calcRoamPos(&target);
        getCurrentChild()->setDynamicParam(target, "TargetPos");
        auto look_at = mRoamCenter;
        look_at.y = mActor->getMtx().getTranslation().y;
        setBoneControlLookAtPos(mActor, look_at);
    }
}

// NON_MATCHING: The start basis loads and contact tangent products are scheduled differently.
bool SwimEnemyRoam::calcRoamPos(sead::Vector3f* pos) {
    auto* actor = mActor;
    if (!actor)
        return false;

    const f32 radius_x = *mRoamXRadius_s;
    const f32 radius_z = *mRoamZRadius_s;
    const f32 height = actor->getMtx().getTranslation().y;
    const f32 speed = actor->getVelocity().length();
    const f32 angle_step = sead::Mathf::deg2rad(speed * 180.0f / (radius_x * sead::Mathf::pi()));
    mRoamAngle += angle_step * ksys::VFR::instance()->getDeltaFrame();
    if (mRoamAngle >= sead::Mathf::pi2() || mRoamAngle <= -sead::Mathf::pi2())
        mRoamAngle = 0.0f;

    pos->set(radius_x * sead::Mathf::sin(mRoamAngle), 0.0f,
             radius_z * sead::Mathf::cos(mRoamAngle));
    const auto offset = *pos;
    pos->x = offset.dot(mRoamStartMtx.getBase(0));
    pos->y = offset.dot(mRoamStartMtx.getBase(1));
    pos->z = offset.dot(mRoamStartMtx.getBase(2));
    *pos += mRoamCenter;
    pos->y = height;

    sead::Vector3f forward;
    actor->getMtx().getBase(forward, 2);
    forward.normalize();
    if (act::hasSteepContact(actor, false) &&
        forward.dot(act::getSteepContact(actor, 0)->separatingNormal) < 0.0f) {
        if (mSteepContactTimer.value <= sead::Mathf::epsilon()) {
            // Follow the contact tangent instead of continuing into the wall.
            auto tangent = act::getSteepContact(actor, 0)->separatingNormal;
            sead::Matrix33f rotation;
            rotation.makeR(sead::Vector3f::ey * sead::Mathf::pi() * 0.5f);
            tangent.rotate(rotation);
            actor->getMtx().getTranslation(*pos);
            *pos += tangent * speed;
            pos->y = height;
        } else {
            mSteepContactTimer.update();
        }
    } else {
        mSteepContactTimer.reset(6.0f);
    }
    return true;
}

void SwimEnemyRoam::leave_() {
    clearBoneControlLookAt(mActor);
}

void SwimEnemyRoam::loadParams_() {
    getStaticParam(&mRoamRadius_s, "RoamRadius");
    getStaticParam(&mRoamRatio_s, "RoamRatio");
    getStaticParam(&mRoamXRadius_s, "RoamXRadius");
    getStaticParam(&mRoamZRadius_s, "RoamZRadius");
}

bool SwimEnemyRoam::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

}  // namespace uking::ai
