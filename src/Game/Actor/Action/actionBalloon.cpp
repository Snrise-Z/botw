#include "Game/Actor/Action/actionBalloon.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/Profiles/actRopeBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actInstParamPack.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/physDefines.h"

namespace uking::action {

Balloon::Balloon(const InitArg& arg) : BalloonBase(arg) {}

Balloon::~Balloon() {
    if (mRopeLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mRopeLink, &accessor))
            accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }

    mRopeActor = nullptr;
}

bool Balloon::init_(sead::Heap* heap) {
    if (!BalloonBase::init_(heap))
        return false;

    setBaseHeight(getActor()->getMtx().getTranslation().y);
    setGravityFactor(0.1f);

    if (!uking::ai::isActorSpawnBlocked()) {
        if (!createRopeActor())
            return false;
    }

    return true;
}

// NON_MATCHING: the two `return true` blocks are not merged into a single block, which changes
// the direction of the branch that checks whether the rope actor name is empty. The instructions
// and the logic are otherwise identical.
bool Balloon::createRopeActor() {
    mRopeActor = nullptr;

    if (mRopeActorName_s.isEmpty())
        return true;

    ksys::act::InstParamPack params;
    params->addPosition(getActor()->getMtx().getTranslation());
    params->addScale(sead::Vector3f(1.0f, *mLength_s, 1.0f));

    auto* actor = ksys::act::ActorCreator::instance()->createActor(
        mRopeActorName_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), &params,
        true, false);
    if (!actor)
        return false;

    mRopeActor = sead::DynamicCast<ksys::act::RopeBase>(actor);
    if (mRopeActor) {
        mRopeLink.acquire(mRopeActor, false);
        return true;
    }

    actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    return false;
}

void Balloon::enter_(ksys::act::ai::InlineParamPack* params) {
    BalloonBase::enter_(params);

    if (!mRopeLink.hasProc() || !mRopeActor)
        return;

    ksys::act::Actor* hungActor = nullptr;
    ksys::phys::RigidBody* hungBody = nullptr;

    if (auto* mapObject = getActor()->getMapObject()) {
        if (auto* linkData = mapObject->getLinkData()) {
            if (linkData->mObjects.size() >= 1) {
                hungActor = linkData->mObjects[0]->tryGetActor(false);
                if (hungActor) {
                    if (auto* cc = hungActor->getCharacterController())
                        hungBody = cc->getRigidBody();
                    else
                        hungBody = hungActor->getMainBody();
                }
            }
        }
    }

    BalloonBase::attachRope(hungActor, hungBody, mRopeHungActOffset_m, mRopeActor);
    mRopeActor->wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
    mRopeActor = nullptr;
    mRopeLink.reset();
}

void Balloon::leave_() {
    BalloonBase::leave_();
}

void Balloon::loadParams_() {
    BalloonBase::loadParams_();
    getStaticParam(&mLength_s, "Length");
    getStaticParam(&mRopeActorName_s, "RopeActorName");
    getMapUnitParam(&mRopeHungActOffset_m, "RopeHungActOffset");
}

void Balloon::setupRopeContactLayers(ksys::phys::RigidBody* ropeBody,
                                     ksys::phys::RigidBody* hungBody,
                                     ksys::act::RopeBase* ropeActor) {
    if (!ropeActor)
        return;

    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntityRope);
    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntityGroundObject);
    ropeActor->enableContactLayer(ksys::phys::ContactLayer::EntityObject);
}

void Balloon::calc_() {
    BalloonBase::calc_();
}

}  // namespace uking::action
