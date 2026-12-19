#include "Game/Actor/AI/aiRemoteBomb.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Chemical/chmObject.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

// The root AI index of the bomb actors that are about to explode.
static constexpr s32 cExplosionReservedRootAiIdx = 7;
// The root AI index of the bomb actors that are being thrown.
static constexpr s32 cThrownRootAiIdx = 2;

RemoteBomb::RemoteBomb(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// An inline copy of the receiver's destructor so that its destruction is inlined into this
// action's destructor, as it is in the original. The out-of-line copy lives in the receiver's own
// translation unit.
inline MessageReceiverDetonateBomb::~MessageReceiverDetonateBomb() = default;

RemoteBomb::~RemoteBomb() = default;

bool RemoteBomb::init_(sead::Heap* heap) {
    mRemoteBombSlots = nullptr;
    return true;
}

// NON_MATCHING: the actor pointer is kept in a callee-saved register across the receiver resets
// instead of being reloaded from the AI at each use; a register allocation difference only.
void RemoteBomb::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* actor = getActor();

    if (!mXLinkKey_s.isEmpty() && actor->getRootAi()->getI() != cExplosionReservedRootAiIdx)
        ksys::xlink::xlinkSearchAndEmit(actor, mXLinkKey_s.cstr(), ksys::xlink::SearchType::Both,
                                        nullptr);

    mBombRegisterMaybe.mReceived = false;
    mBombRegisterMaybe.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mBombRegisterMaybe;
        receiver.resetPayload();
    }

    mLifted.mReceived = false;
    mLifted.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mLifted;
        receiver.resetPayload();
    }

    if (actor->getRootAi()->getI() == cExplosionReservedRootAiIdx) {
        if (auto* chemicals = actor->getChemical()) {
            if (auto* bomb = chemicals->getStuff("bomb"))
                bomb->ignite();
        }
        ksys::act::disableAllAttClients(actor);
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        actor->clearFadeInCreate();
        changeToExplosionReserved();
    } else if (auto* parent = actor->getConnectedCalcParent();
               sead::IsDerivedFrom<ksys::act::BaseProc>(parent) &&
               (actor->getActorFlags2().isOn(
                    ksys::act::Actor::ActorFlag2::HasConnectedCalcParent) ||
                isCarried(actor))) {
        // The bomb was attached to the actor that picked it up.
        if (mRemoteBombSlots)
            mRemoteBombSlots->detachRemoteBomb(actor);
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent);
        if (isRootAiParamINot5())
            *mIsIgniteCarriedBomb_a = true;
        if (auto* body = actor->getMainBody())
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
        mGrab.mReceived = false;
        mGrab.mLink.reset();
        {
            uking::act::MessageReceiverLink& receiver = mGrab;
            receiver.resetPayload();
        }
        ksys::act::disableAllAttClients(actor);
        changeChild("所持");
    } else if (actor->getRootAi()->getI() == cThrownRootAiIdx) {
        if (mRemoteBombSlots)
            mRemoteBombSlots->detachRemoteBomb(actor);
        ksys::act::disableAllAttClients(actor);
        changeChild("投擲生成");
    } else {
        if (mRemoteBombSlots)
            mRemoteBombSlots->detachRemoteBomb(actor);
        if (auto* body = actor->getMainBody())
            body->changeMotionType(ksys::phys::MotionType::Dynamic);
        changeChild("待機");
    }

    if (auto* chemical = actor->getChemicalStuff())
        chemical->mLightningStrikeTimer = *mWindRatio_s;
}

void RemoteBomb::leave_() {
    if (mRemoteBombSlots) {
        if (getActor()->isDelete() || getActor()->isDeleteRequested())
            mRemoteBombSlots->setRemoteBombStateBit(getActor(), 0, false);
    }

    if (auto* chemical = getActor()->getChemicalStuff())
        chemical->mLightningStrikeTimer = 1.0f;
}

// NON_MATCHING: the actor pointer is kept in a callee-saved register instead of being reloaded
// from the AI at each use, and the "bomb" chemical block is placed out of line; register
// allocation and block layout differences only.
void RemoteBomb::calc_() {
    auto* actor = getActor();
    if (auto* body = actor->getMainBody())
        body->clearDeactivationDisabled(false);

    if (isCurrentChild("爆発")) {
        actor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
        return;
    }

    if (mCancelBomb.mReceived) {
        ksys::xlink::xlinkSearchAndEmit(actor, "Cancel", ksys::xlink::SearchType::Both, nullptr);
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        return;
    }

    if (auto* chemicals = actor->getChemical()) {
        if (auto* bomb = chemicals->getStuff("bomb")) {
            if (bomb->getElementState() == 4) {
                changeToExplodeChild();
                return;
            }

            if (!isCurrentChild("爆発予約") &&
                (mDetonateBomb.mReceived || canBreakRemoteBomb(actor))) {
                if (!uking::act::isChemicalFlag2Set(bomb))
                    uking::act::addChemicalToWorld(bomb);
                bomb->ignite();
                changeToExplosionReserved();
                return;
            }
        }
    }

    if (isCurrentChild("爆発予約"))
        return;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("爆発"))
            actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        else
            changeChild("待機");
        return;
    }
    if (!child->isChangeable())
        return;

    if (auto* body = actor->getMainBody();
        body && body->getMotionType() == ksys::phys::MotionType::Keyframed) {
        ksys::act::enableAllAttClients(actor);
        mIsBodyKeyframed = true;
    } else if (auto* held_state = actor->getHeldState();
               held_state && uking::act::isActorSpeedAboveOne(held_state)) {
        ksys::act::disableAllAttClients(actor);
    } else {
        ksys::act::enableAllAttClients(actor);
    }

    if (!mGrab.mReceived)
        return;

    if (isRootAiParamINot5())
        *mIsIgniteCarriedBomb_a = true;
    if (auto* body = actor->getMainBody())
        body->changeMotionType(ksys::phys::MotionType::Dynamic);
    mGrab.mReceived = false;
    mGrab.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mGrab;
        receiver.resetPayload();
    }
    ksys::act::disableAllAttClients(actor);
    changeChild("所持");
}

void RemoteBomb::changeToExplosionReserved() {
    mGrab.mReceived = false;
    mGrab.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mGrab;
        receiver.resetPayload();
    }

    if (mRemoteBombSlots) {
        mRemoteBombSlots->setRemoteBombStateBit(getActor(), 0, false);
        mRemoteBombSlots->setRemoteBombStateBit(getActor(), 3, true);
    }

    ksys::act::disableAllAttClients(getActor());
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    getActor()->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, true);
    changeChild("爆発予約");
}

void RemoteBomb::changeToExplodeChild() {
    mGrab.mReceived = false;
    mGrab.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mGrab;
        receiver.resetPayload();
    }

    if (mRemoteBombSlots) {
        mRemoteBombSlots->setRemoteBombStateBit(getActor(), 0, false);
        mRemoteBombSlots->setRemoteBombStateBit(getActor(), 3, true);
    }

    ksys::act::disableAllAttClients(getActor());
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::Invisible);
    changeChild("爆発");
}

// NON_MATCHING: the branches to the receive() bodies are taken instead of falling through to
// them, the shared "return false" blocks are not merged, and the address of the lifted receiver's
// target link is kept in a callee-saved register instead of being recomputed; block layout and
// register allocation differences only.
bool RemoteBomb::handleMessage_(const ksys::Message& message) {
    if (mBombRegisterMaybe.receive(message) & 1) {
        mRemoteBombSlots =
            static_cast<uking::RuneMgr::RemoteBombSlotsMaybe*>(mBombRegisterMaybe.mUserData);
        if (!mRemoteBombSlots)
            return false;

        mRemoteBombSlots->setRemoteBombStateBit(mActor, 0, true);
        return true;
    }

    if (mDetonateBomb.receive(message) & 1) {
        if (mRemoteBombSlots) {
            mRemoteBombSlots->setRemoteBombStateBit(mActor, 0, false);
            mRemoteBombSlots->setRemoteBombStateBit(mActor, 3, true);
        }
        mActor->setFlag(ksys::act::Actor::ActorFlag::IsExcludedFromEvents, true);
        return true;
    }

    if (!isCurrentChild("爆発") && (mCancelBomb.receive(message) & 1))
        return true;

    if (isCurrentChild("待機")) {
        if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent))
            return false;
        if (mGrab.mReceived || mLifted.mReceived)
            return false;

        if (mGrab.receive(message) & 1) {
            attachToLinkedActorAndResetCarriedState(mGrab, mActor);
            return true;
        }

        if (mLifted.receive(message) & 1) {
            if (mRemoteBombSlots)
                mRemoteBombSlots->attachRemoteBombToActor(mActor, mLifted.mTargetLink);
            return true;
        }
    }

    if (isCurrentChild("所持")) {
        if (mActor->getActorFlags2().isOn(ksys::act::Actor::ActorFlag2::HasConnectedCalcParent))
            return false;
        if (mLifted.mReceived)
            return false;

        if (mLifted.receive(message) & 1) {
            if (mRemoteBombSlots)
                mRemoteBombSlots->attachRemoteBombToActor(mActor, mLifted.mTargetLink);
            return true;
        }
    }

    return false;
}

void RemoteBomb::loadParams_() {
    getStaticParam(&mWindRatio_s, "WindRatio");
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getAITreeVariable(&mIsIgniteCarriedBomb_a, "IsIgniteCarriedBomb");
}

}  // namespace uking::ai
