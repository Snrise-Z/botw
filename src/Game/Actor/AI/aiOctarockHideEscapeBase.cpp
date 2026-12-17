#include "Game/Actor/AI/aiOctarockHideEscapeBase.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

OctarockHideEscapeBase::OctarockHideEscapeBase(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

OctarockHideEscapeBase::~OctarockHideEscapeBase() = default;

bool OctarockHideEscapeBase::isChangeable() const {
    return false;
}

bool OctarockHideEscapeBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void OctarockHideEscapeBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(30.0f);
    disableEntityContactLayers();
    changeChild("隠れる", params);
}

void OctarockHideEscapeBase::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("隠れる")) {
            changeToMove();
        } else if (isCurrentChild("移動")) {
            connectSleepingLinkedActorAsChild();
            mActor->setModelDrawEnabled(false);
            if (auto* cc = mActor->getCharacterController())
                cc->setContactNone();
            changeChild("飛び出す", nullptr);
        } else {
            auto* connected = mActor->getConnectedCalcChild();
            if (sead::IsDerivedFrom<ksys::act::Actor>(connected) && connected->isCalc())
                setFinished();
            else if (!mLinkedActorLink.hasProc() || mTimer.value <= sead::Mathf::epsilon())
                setFailed();
            else
                mTimer.update();
        }
    } else {
        child->isChangeable();
    }

    if (!isCurrentChild("隠れる"))
        connectSleepingLinkedActorAsChild();

    if (isCurrentChild("飛び出す"))
        grabConnectedChildActor();

    if (isCurrentChild("移動"))
        getCurrentChild()->setDynamicParam(*getTargetPos(), "TargetPos");
}

// NON_MATCHING: the compiler assigns the `this` pointer and the cached actor pointer to the
// opposite callee-saved registers; every instruction and all logic is otherwise the same.
void OctarockHideEscapeBase::connectSleepingLinkedActorAsChild() {
    auto* actor = mActor;
    if (actor->getConnectedCalcChild())
        return;

    if (!mLinkedActorLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLinkedActorLink, &accessor);
    if (accessor.isStateSleep()) {
        // 0x08000001: sent to the target actor to notify it that it is being grabbed.
        sendMessageMaybe(*accessor.getMessageTransceiverId(), 0x08000001, actor);
        accessor.setThisActorAsChild(actor, false);
    }
}

// NON_MATCHING: the grab-message temporary is placed four bytes lower on the stack; every
// instruction and all logic is otherwise the same.
bool OctarockHideEscapeBase::grabConnectedChildActor() {
    auto* actor = mActor;
    auto* child = sead::DynamicCast<ksys::act::Actor>(actor->getConnectedCalcChild());
    if (child) {
        if (mLinkedActorLink.hasProcInCalcState()) {
            mLinkedActorLink.reset();
            return true;
        }

        if (child->isSleep() && !isCarried(child) && isGroundRayFromBoneToAboveActorClear(this)) {
            // 0x08000001: sent to the child actor to notify it that it is being grabbed.
            sendMessageMaybe(*child->getMesTransceiverId(), 0x08000001, actor);
            attachGrabbedActor(actor, child, false);
            setCarriedStateHeldMaybe(child);
        }
    } else {
        connectSleepingLinkedActorAsChild();
    }

    return false;
}

void OctarockHideEscapeBase::leave_() {
    if (mLinkedActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mLinkedActorLink, &accessor);
        if (accessor.isStateSleep()) {
            accessor.setThisActorAsChild(mActor, false);
            accessor.wakeUp(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
    }
    mLinkedActorLink.reset();
}

void OctarockHideEscapeBase::disableEntityContactLayers() {
    auto* cc = mActor->getCharacterController();
    if (!cc)
        return;

    cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC);
    cc->disableContactLayer(ksys::phys::ContactLayer::EntityNPC_NoHitPlayer);
    cc->disableContactLayer(ksys::phys::ContactLayer::EntityObject);
    cc->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
    cc->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
    cc->disableContactLayer(ksys::phys::ContactLayer::EntityRope);
}

void OctarockHideEscapeBase::changeToMove() {
    sleepCalcChildAndShowModel();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("移動", &pack);
}

void OctarockHideEscapeBase::sleepCalcChildAndShowModel() {
    auto* child = mActor->getConnectedCalcChild();
    if (sead::IsDerivedFrom<ksys::act::Actor>(child)) {
        mLinkedActorLink.acquire(child, false);
        child->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
    }

    mActor->setModelDrawEnabled(true);
}

sead::Vector3f* OctarockHideEscapeBase::getTargetPos() {
    return mTargetPos_d;
}

void OctarockHideEscapeBase::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
