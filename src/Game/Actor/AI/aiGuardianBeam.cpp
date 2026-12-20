#include "Game/Actor/AI/aiGuardianBeam.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/actBeamBase.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

GuardianBeam::GuardianBeam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

GuardianBeam::~GuardianBeam() = default;

// NON_MATCHING: the two null checks of the result are emitted in the opposite order; only the
// register allocation of the two comparisons differs.
bool GuardianBeam::init_(sead::Heap* heap) {
    mMainBody = mActor->getMainBody();
    mAtkBody = mActor->findPhysicsBodyByName("Atk", "AtkBody");
    return mMainBody && mAtkBody;
}

void GuardianBeam::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->setElementState(0, 3, false, true, false);

    if (auto* physics = mActor->getPhysics())
        physics->applyRigidBodyParams();

    if (mMainBody) {
        mMainBody->setTransform(mActor->getMtx());
        mMainBody->enableContactLayer(ksys::phys::ContactLayer::EntityNPC);
        mMainBody->addToWorld();
    }

    if (mAtkBody) {
        mAtkBody->setTransform(mActor->getMtx());
        mAtkBody->enableContactLayer(ksys::phys::ContactLayer::SensorNPC);
        mAtkBody->addToWorld();
    }

    sead::Vector3f home_pos;
    mActor->getHomePos(&home_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(home_pos, "EyePos", -1);
    changeChild("着弾前", &pack);
}

void GuardianBeam::calc_() {
    sead::Vector3f home_pos = sead::Vector3f::zero;
    mActor->getHomePos(&home_pos);

    if (isCurrentChild("着弾前")) {
        getCurrentChild()->setDynamicParam(home_pos, "EyePos");

        f32 max_distance = *mMaxDistance_s;
        if (auto* beam = sead::DynamicCast<uking::act::BeamBase>(mActor))
            max_distance = sead::Mathf::min(max_distance, beam->getBeamLength());

        if ((home_pos - mActor->getMtx().getTranslation()).squaredLength() >
            max_distance * max_distance) {
            if (mMainBody) {
                mMainBody->setPosition(mActor->getMtx().getTranslation());
                mMainBody->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
            }
            if (mAtkBody) {
                mAtkBody->setPosition(mActor->getMtx().getTranslation());
                mAtkBody->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
            }
            changeToExplosion();
            return;
        }
    }

    auto* child = getCurrentChild();
    if (!child)
        return;
    if (!child->isFinished() && !child->isFailed() && !child->isChangeable())
        return;

    if (isCurrentChild("着弾前")) {
        changeToExplosion();
    } else if (isCurrentChild("爆発")) {
        if (mAtkBody)
            mAtkBody->removeFromWorld();
        if (mMainBody)
            mMainBody->removeFromWorld();
        changeChild("爆発後", nullptr);
    } else if (isCurrentChild("爆発後")) {
        mActor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        if (auto* chemical = mActor->getChemicalStuff())
            chemical->setElementState(0, 3, false, true, false);
        setFinished();
    }
}

void GuardianBeam::changeToExplosion() {
    if (auto* chemical = mActor->getChemicalStuff())
        chemical->ignite();

    if (mMainBody)
        mMainBody->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());

    if (mAtkBody) {
        mAtkBody->removeFromWorld();
        mAtkBody->setLinearVelocity(sead::Vector3f::zero, sead::Mathf::epsilon());
    }

    changeChild("爆発", nullptr);
}

void GuardianBeam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void GuardianBeam::loadParams_() {
    getStaticParam(&mMaxDistance_s, "MaxDistance");
}

}  // namespace uking::ai
