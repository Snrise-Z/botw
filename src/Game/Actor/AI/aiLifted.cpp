#include "Game/Actor/AI/aiLifted.h"

#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/actHeldState.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

/// Sent to the actor that was being carried when the player releases it.
static constexpr u32 cReleasedMessageType = 0x08000002;

Lifted::Lifted(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the original inlines MessageReceiverLifted::~MessageReceiverLifted() into this
// destructor; the receiver's destructor is defined out of line, so this one calls it instead.
// Codegen only.
Lifted::~Lifted() = default;

void Lifted::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);

    _40 = 0;
    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    {
        // Call resetPayload() through the base interface: the original dispatches it virtually.
        uking::act::MessageReceiverLink& receiver = mReceiver;
        receiver.resetPayload();
    }

    ksys::act::Actor* actor = mActor;
    if (auto* body = actor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Dynamic);

    mIsWaitingToBeCarried = false;
    ksys::act::disableAllAttClients(actor);

    if (!isRootAiParamINot5() &&
        (actor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent) ||
         isCarried(actor))) {
        // The original reloads the actor for this access instead of reusing the local pointer.
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
        changeChild("所持");
    } else {
        changeChild("待機");
    }
}

void Lifted::calc_() {
    ksys::act::Actor* actor = mActor;
    if (auto* physics = actor->getPhysics())
        physics->clearReleasedFromCarried();

    const ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("所持")) {
            setFailed();
            actor->resetConnectedCalcParent(false);
        } else if (isCurrentChild("投擲") || isCurrentChild("設置")) {
            setFinished();
        }
    }

    if (isCurrentChild("所持")) {
        auto* parent = sead::DynamicCast<ksys::act::Actor>(actor->getConnectedCalcParent());
        if (!parent ||
            parent->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::IsGearMgrTarget)) {
            // The actor is no longer carried by a valid carrier.
            if (isCarriedStateThrownMaybe(actor)) {
                if (auto* held_state = actor->getHeldState();
                    held_state && held_state->mIsShootByPlayer) {
                    changeToHurlChild(*getCarriedThrowVelocityMaybe(actor), true);
                    return;
                }
            }
            setFailed();
            return;
        }

        if (isCarriedStateThrownMaybe(actor)) {
            const bool is_by_player =
                sead::IsDerivedFrom<uking::act::PlayerBase>(actor->getConnectedCalcParent());
            changeToHurlChild(*getCarriedThrowVelocityMaybe(actor), is_by_player);
            return;
        }

        if (isCarriedStatePutMaybe(actor) || isCarriedStateDroppedMaybe(actor)) {
            changeChild("設置");
            return;
        }

        // The player can ask the actor it is carrying to delete itself.
        auto* carrier = sead::DynamicCast<uking::act::PlayerBase>(actor->getConnectedCalcParent());
        if (carrier && carrier->mPlayerFlags6.isOnBit(10)) {
            actor->resetConnectedCalcParent(false);
            actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        }
    } else if (isCurrentChild("待機")) {
        if (!actor->getConnectedCalcParent()) {
            setFailed();
            return;
        }
        if (!isCarried(actor)) {
            mIsWaitingToBeCarried = true;
            return;
        }
        // The original reloads the actor for this access instead of reusing the local pointer.
        mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
        changeChild("所持");
    }
}

// NON_MATCHING: only register allocation differs. Both branches fill the same parameters in
// the same order, but the original keeps the vtable pointer of the string temporaries and the
// actor in callee-saved registers across both branches, while this build reloads the vtable
// pointer in the tail that the two branches share.
void Lifted::changeToHurlChild(const sead::Vector3f& direction, bool is_shoot_by_player) {
    ksys::act::ai::InlineParamPack params;

    // "Power" is the length of the target direction, "TargetDir" the normalized direction.
    if (direction.x == 0 && direction.y == 0 && direction.z == 0) {
        params.addFloat(0.0f, "Power", -1);
        params.addVec3(direction, "TargetDir", -1);
    } else {
        sead::Vector3f target_dir = direction;
        const f32 power = target_dir.normalize();
        params.addFloat(power, "Power", -1);
        params.addVec3(target_dir, "TargetDir", -1);
    }
    params.addBool(is_shoot_by_player, "IsShootByPlayer", -1);

    mActor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
    changeChild("投擲", &params);
}

void Lifted::leave_() {
    ksys::act::ai::Ai::leave_();

    ksys::act::Actor* actor = mActor;
    actor->resetConnectedCalcParent(false);
    resetCarriedStateMaybe(actor);

    if (*mIsGetItem_s) {
        ksys::act::enableAttClient(actor, "Catch");
        ksys::act::enableAttClient(actor, "Pick");
        ksys::act::enableAttClient(actor, "NoticeDo");
        ksys::act::enableAttClient(actor, "AutoAim");
        ksys::act::enableAttClient(actor, "NameBalloon");
    } else {
        ksys::act::enableAllAttClients(actor);
    }

    actor->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
    if (auto* physics = actor->getPhysics())
        physics->resetReleasedFromCarried();
}

// NON_MATCHING: only the layout of the two return paths differs. The original lets the
// "handled" path fall through into the epilogue, while this build places the "handled" block
// at the end of the function and branches over the "not handled" block to reach it, which
// costs one extra branch.
bool Lifted::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cReleasedMessageType) {
        ksys::act::Actor* actor = mActor;
        actor->resetConnectedCalcParent(false);
        if (isCurrentChild("所持")) {
            if (auto* physics = actor->getPhysics())
                physics->setReleasedFromCarried();
            changeChild("待機");
            setFinished();
        }
        return true;
    }

    // The receiver only listens for the "lifted" messages while the "投擲" child is active.
    if (!isCurrentChild("投擲"))
        return false;

    // Do not accept a new carrier while another actor drives this one's transformation.
    if (sead::IsDerivedFrom<ksys::act::Actor>(mActor->getConnectedCalcParent()))
        return false;
    if (mReceiver.mReceived)
        return false;

    return mReceiver.receive(message) != 0;
}

void Lifted::loadParams_() {
    getStaticParam(&mIsGetItem_s, "IsGetItem");
}

}  // namespace uking::ai
