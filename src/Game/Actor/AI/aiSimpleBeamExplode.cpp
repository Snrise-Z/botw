#include "Game/Actor/AI/aiSimpleBeamExplode.h"

#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"

namespace uking::ai {

SimpleBeamExplode::SimpleBeamExplode(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SimpleBeamExplode::~SimpleBeamExplode() = default;

bool SimpleBeamExplode::init_(sead::Heap* heap) {
    mMainBody = mActor->getMainBody();
    mAtkBody = mActor->findPhysicsBodyByName("Atk", "AtkBody");
    return true;
}

void SimpleBeamExplode::enter_(ksys::act::ai::InlineParamPack* params) {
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

void SimpleBeamExplode::calc_() {
    sead::Vector3f home_pos = sead::Vector3f::zero;
    mActor->getHomePos(&home_pos);

    if (isCurrentChild("着弾前")) {
        getCurrentChild()->setDynamicParam(home_pos, "EyePos");
        if ((home_pos - mActor->getMtx().getTranslation()).squaredLength() >
            *mMaxDistance_s * *mMaxDistance_s) {
            onPreImpactEnd();
            return;
        }
    }

    auto* child = getCurrentChild();
    if (!child)
        return;
    if (!child->isFinished() && !child->isFailed() && !child->isChangeable())
        return;

    if (isCurrentChild("着弾前")) {
        onPreImpactEnd();
        return;
    }

    if (!isCurrentChild("後処理"))
        return;

    if (*mIsDelete_s)
        mActor->deleteAndEmit(ksys::act::BaseProc::DeleteReason::Normal);
    else
        mActor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);

    if (auto* chemical = mActor->getChemicalStuff())
        chemical->setElementState(0, 3, false, true, false);

    setFinished();
}

void SimpleBeamExplode::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleBeamExplode::loadParams_() {
    getStaticParam(&mMaxDistance_s, "MaxDistance");
    getStaticParam(&mIsDelete_s, "IsDelete");
}

void SimpleBeamExplode::onPreImpactEnd() {
    changeToPostProcess();
}

void SimpleBeamExplode::changeToPostProcess() {
    removeRigidBodyFromWorld();

    if (mMainBody && mMainBody->isAddedToWorld()) {
        mMainBody->removeFromWorld();
        mMainBody->setLinearVelocity(sead::Vector3f::zero);
    }

    changeChild("後処理", nullptr);
}

void SimpleBeamExplode::removeRigidBodyFromWorld() {
    if (mAtkBody && mAtkBody->isAddedToWorld()) {
        mAtkBody->removeFromWorld();
        mAtkBody->setLinearVelocity(sead::Vector3f::zero);
    }
}

}  // namespace uking::ai
