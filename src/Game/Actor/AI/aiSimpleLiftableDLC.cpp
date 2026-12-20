#include "Game/Actor/AI/aiSimpleLiftableDLC.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Zero-initialised u32 whose address the original passes as the first argument of the debug text
// calls; its meaning is not known.
static const u32 sZeroParam = 0;

SimpleLiftableDLC::SimpleLiftableDLC(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the original inlines MessageReceiverLifted::~MessageReceiverLifted() into this
// destructor; that destructor is defined out of line, so this one calls it instead. Codegen only.
SimpleLiftableDLC::~SimpleLiftableDLC() = default;

bool SimpleLiftableDLC::init_(sead::Heap* heap) {
    mGrabReceiver.mReceived = false;
    mGrabReceiver.mLink.reset();
    static_cast<uking::act::MessageReceiverLink&>(mGrabReceiver).resetPayload();

    // Call resetPayload() through the base interface: the original dispatches it virtually.
    uking::act::MessageReceiverLink& lifted = mLiftedReceiver;
    lifted.mReceived = false;
    lifted.mLink.reset();
    lifted.resetPayload();
    return true;
}

void SimpleLiftableDLC::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::disableAttClient(mActor, "Grab");
    mGrabAttClientEnabled = false;

    // Call resetPayload() through the base interface: the original dispatches it virtually.
    uking::act::MessageReceiverLink& lifted = mLiftedReceiver;
    lifted.mReceived = false;
    lifted.mLink.reset();
    lifted.resetPayload();

    changeToCarryStateChild();
}

void SimpleLiftableDLC::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleLiftableDLC::loadParams_() {
    getStaticParam(&mScaleToLiftUp_s, "ScaleToLiftUp");
}

// NON_MATCHING: only register allocation differs. This build reloads the actor from the AI at
// several points instead of keeping it in a callee-saved register as the original does.
void SimpleLiftableDLC::changeToCarryStateChild() {
    ksys::act::Actor* actor = mActor;
    ksys::act::BaseProc* parent = actor->getConnectedCalcParent();
    const bool parent_is_actor = sead::IsDerivedFrom<ksys::act::BaseProc>(parent);

    if (!parent_is_actor ||
        !actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent)) {
        const s32 i = actor->getRootAi()->getI();
        if (i == 2) {
            changeChild("投擲生成");
            return;
        }

        if (!(parent_is_actor && i != 5 && isCarried(actor))) {
            if (!actor->getMapObject() && actor->getMainBody())
                actor->getMainBody()->changeMotionType(ksys::phys::MotionType::Dynamic);
            changeChild("通常");
            return;
        }

        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
    }

    if (actor->getPhysics())
        actor->getPhysics()->resetRigidBodyMotion();
    ksys::act::disableAllAttClients(actor);
    mGrabReceiver.mReceived = false;
    mGrabReceiver.mLink.reset();
    static_cast<uking::act::MessageReceiverLink&>(mGrabReceiver).resetPayload();
    changeChild("所持");
}

// NON_MATCHING: only register allocation differs. This build reloads the actor from the AI
// instead of keeping it in a callee-saved register as the original does.
void SimpleLiftableDLC::calc_() {
    updateGrabAttClient();

    ksys::act::Actor* actor = mActor;
    if (mGrabAttClientEnabled && isCurrentChild("通常") &&
        (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent) ||
         mGrabReceiver.mReceived)) {
        if (actor->getPhysics())
            actor->getPhysics()->resetRigidBodyMotion();
        ksys::act::disableAllAttClients(actor);
        mGrabReceiver.mReceived = false;
        mGrabReceiver.mLink.reset();
        static_cast<uking::act::MessageReceiverLink&>(mGrabReceiver).resetPayload();
        changeChild("所持");
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed())
        changeChild("通常");
}

// NON_MATCHING: only register allocation and the operand order of the floating-point comparison
// differ; the same calls are made with the same arguments.
void SimpleLiftableDLC::updateGrabAttClient() {
    const f32 scale = *mScaleToLiftUp_s;
    const f32 actor_scale = mActor->getScale().x;

    if (actor_scale > scale) {
        if (mGrabAttClientEnabled) {
            mGrabAttClientEnabled = false;
            ksys::act::disableAttClient(mActor, "Grab");
        }
    } else {
        if (!mGrabAttClientEnabled) {
            mGrabAttClientEnabled = true;
            ksys::act::enableAttClient(mActor, "Grab");
        }
    }

    if (!mIsGrabAttClientDebugEnabled)
        return;

    debugPrintMaybe(&sZeroParam, mActor->getMtx().getTranslation(), sead::Color4f::cGreen,
                    "%s%.2f/%.2f", mGrabAttClientEnabled ? "○" : "×", actor_scale, scale);
}

// NON_MATCHING: the result of the grab receiver's receive() is tested with the opposite branch
// and the success block is emitted at the end of the function instead of inline. The instructions
// and their order are otherwise the same.
bool SimpleLiftableDLC::handleMessage_(const ksys::Message& message) {
    ksys::act::Actor* actor = mActor;
    if (mGrabAttClientEnabled && isCurrentChild("通常") &&
        !actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent) &&
        !mGrabReceiver.mReceived) {
        if (mGrabReceiver.receive(message) & 1) {
            attachToLinkedActorAndResetCarriedState(mGrabReceiver, actor);
            return true;
        }
    }

    if (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent))
        return false;
    if (mGrabReceiver.mReceived)
        return false;
    if (mLiftedReceiver.mReceived)
        return false;
    if (actor->getConnectedCalcParent())
        return false;

    return mLiftedReceiver.receive(message);
}

}  // namespace uking::ai
