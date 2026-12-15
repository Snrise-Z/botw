#include "Game/RuneMgr.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"

namespace uking {

SEAD_SINGLETON_DISPOSER_IMPL(RuneMgr)

RuneMgr::RemoteBombSlotsMaybe::RemoteBombSlotsMaybe()
    : mTransceiver(this), mBombRegisterSender(&mTransceiver), mDetonateSender(&mTransceiver) {}

// NON_MATCHING: the trivial base MessageSender destructor for mBombRegisterSender is not
// re-emitted, so one vptr store is missing (codegen difference only).
RuneMgr::RemoteBombSlotsMaybe::~RemoteBombSlotsMaybe() = default;

// NON_MATCHING: the per-slot lookup blocks are scheduled differently; logic is identical.
void RuneMgr::RemoteBombSlotsMaybe::handleAck(const ksys::MessageAck& ack) {
    if (ack.getType().value != 0x800003c)
        return;

    const ksys::MesTransceiverId& dest = ack.getDestination();

    s32 index = -1;
    {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&mSlots[0].mBombLink, &acc);
        const ksys::MesTransceiverId* id = acc.getMessageTransceiverId();
        if (dest.queue_id == id->queue_id && dest.id == id->id)
            index = 0;
    }
    if (index < 0) {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&mSlots[1].mBombLink, &acc);
        const ksys::MesTransceiverId* id = acc.getMessageTransceiverId();
        if (dest.queue_id == id->queue_id && dest.id == id->id)
            index = 1;
    }
    if (index < 0) {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&mSlots[2].mBombLink, &acc);
        const ksys::MesTransceiverId* id = acc.getMessageTransceiverId();
        if (dest.queue_id == id->queue_id && dest.id == id->id)
            index = 2;
    }
    if (index < 0)
        return;

    if (ack.isDestinationValid() && ack.isSuccess())
        mSlots[index].mState |= 2;
    else
        mSlots[index].mState &= static_cast<u8>(~2);
}

void RuneMgr::RemoteBombSlotsMaybe::resetRemoteBombs() {
    for (s32 i = 0; i < cNumSlots; ++i) {
        mSlots[i].mBombLink.reset();
        mSlots[i].mState = 0;
    }
    mBombRegisterSender.mUserData = this;
}

// NON_MATCHING: stack frame and block scheduling differ because the accessor scopes are laid out
// differently; the logic is identical.
void RuneMgr::RemoteBombSlotsMaybe::updateRemoteBombs() {
    for (s32 i = 0; i < cNumSlots; ++i) {
        Slot& slot = mSlots[i];
        bool already_handled = false;

        if (!(slot.mState & 2) && slot.mBombLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess acc;
            ksys::act::acquireActor(&slot.mBombLink, &acc);
            if (!acc.isDeleted()) {
                mBombRegisterSender.sendMessageToProcLink(&slot.mBombLink, true);
                already_handled = true;
            }
        }

        if (!already_handled) {
            bool reset = true;
            if (slot.mBombLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess acc;
                ksys::act::acquireActor(&slot.mBombLink, &acc);
                reset = acc.isDeleted();
            }
            if (reset) {
                slot.mState = 0;
                slot.mBombLink.reset();
            }
        }

        if (slot.mState & 4) {
            if (slot.mBombLink.hasProc()) {
                ksys::act::ActorLinkConstDataAccess acc;
                ksys::act::acquireActor(&slot.mBombLink, &acc);
                if (!acc.isDeleted()) {
                    detonateRemoteBomb(i);
                    continue;
                }
            }
        }

        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&slot.mBombLink, &acc);
        if (!acc.isStateSleep())
            continue;

        if (slot.mAttachLink.hasProc()) {
            ksys::act::ActorLinkConstDataAccess attach_acc;
            ksys::act::acquireActor(&slot.mAttachLink, &attach_acc);
            acc.setMtx(attach_acc.getActorMtx());
        } else if (slot.mState & 0x10) {
            removeRemoteBomb(i);
        }
    }
}

bool RuneMgr::RemoteBombSlotsMaybe::isRemoteBombAlive(s32 index) {
    Slot& slot = getSlot(index);
    if (!slot.mBombLink.hasProc())
        return false;

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(&slot.mBombLink, &acc);
    return !acc.isDeleted();
}

bool RuneMgr::RemoteBombSlotsMaybe::detonateRemoteBomb(s32 index) {
    if (!isRemoteBombAlive(index))
        return false;

    Slot& slot = getSlot(index);
    slot.mState |= 4;

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(&slot.mBombLink, &acc);
    if (acc.isStateSleep()) {
        sead::Matrix34f mtx;
        if (slot.mAttachLink.hasProc()) {
            MessageSenderDetonateSwallowedBomb& sender = mDetonateSender;
            mLock.lock();
            sender.mProcLink = slot.mBombLink;
            mLock.unlock();
            sender.sendMessageToProcLink(&slot.mAttachLink, true);

            ksys::act::ActorLinkConstDataAccess attach_acc;
            ksys::act::acquireActor(&slot.mAttachLink, &attach_acc);
            mtx = attach_acc.getActorMtx();
            if (attach_acc.getProfile() == "Sandworm")
                attach_acc.getRigidBodyMtx(&mtx, "Spine_1");
        } else if (!ksys::act::acc::getMtx(acc, &mtx)) {
            mtx = acc.getActorMtx();
        }
        acc.setProperties(mtx, nullptr, nullptr, nullptr, false, 7, -1);
    }

    ksys::MessageTransceiverTxOnly& transceiver = mTransceiver;
    const ksys::MesTransceiverId* id;
    {
        ksys::act::ActorLinkConstDataAccess send_acc;
        ksys::act::acquireActor(&slot.mBombLink, &send_acc);
        id = send_acc.getMessageTransceiverId();
    }
    transceiver.sendMessage(*id, ksys::MessageType(0x800000a), nullptr, true);

    return true;
}

// NON_MATCHING: register allocation/block layout around the two accessor scopes differs.
void RuneMgr::RemoteBombSlotsMaybe::removeRemoteBomb(s32 index) {
    Slot& slot = getSlot(index);
    if (!slot.mBombLink.hasProc())
        return;

    {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&slot.mBombLink, &acc);
        if (acc.isDeleted())
            return;
    }

    ksys::act::ActorLinkConstDataAccess acc;
    if (ksys::act::acquireActor(&slot.mBombLink, &acc) && !acc.isStateCalc()) {
        acc.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
        slot.mBombLink.reset();
        slot.mState = 0;
        slot.mAttachLink.reset();
    } else {
        ksys::act::ActorLinkConstDataAccess acc2;
        ksys::act::acquireActor(&slot.mBombLink, &acc2);
        const ksys::MesTransceiverId* id = acc2.getMessageTransceiverId();
        mTransceiver.sendMessage(*id, ksys::MessageType(0x8000004), nullptr, true);
    }
}

f32 RuneMgr::RemoteBombSlotsMaybe::getRemoteBombDistance(s32 index, const sead::Vector3f& pos) {
    Slot& slot = getSlot(index);
    if (!slot.mBombLink.hasProc())
        return sead::Mathf::maxNumber();

    {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&slot.mBombLink, &acc);
        if (acc.isDeleted())
            return sead::Mathf::maxNumber();
    }

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(&slot.mBombLink, &acc);
    const sead::Vector3f trans = acc.getActorMtx().getTranslation();
    return (trans - pos).length();
}

f32 RuneMgr::RemoteBombSlotsMaybe::getRemoteBombDirectionAngle(s32 index,
                                                               const sead::Vector3f& pos) {
    Slot& slot = getSlot(index);
    if (!slot.mBombLink.hasProc())
        return 0.0f;

    {
        ksys::act::ActorLinkConstDataAccess acc;
        ksys::act::acquireActor(&slot.mBombLink, &acc);
        if (acc.isDeleted())
            return 0.0f;
    }

    ksys::act::ActorLinkConstDataAccess acc;
    ksys::act::acquireActor(&slot.mBombLink, &acc);
    const sead::Vector3f trans = acc.getActorMtx().getTranslation();
    return sead::Mathf::rad2deg(sead::Mathf::atan2(trans.x - pos.x, trans.z - pos.z));
}

// NON_MATCHING: clang clears the state bits with a single "bit clear" instruction instead of the
// original's complement-then-and, a pure instruction-selection difference.
void RuneMgr::RemoteBombSlotsMaybe::setRemoteBombStateBit(ksys::act::BaseProc* proc, s32 bit,
                                                          bool on) {
    const s32 mask = 1 << bit;
    if (on) {
        if (mSlots[0].mBombLink.hasProcById(proc))
            mSlots[0].mState |= mask;
        if (mSlots[1].mBombLink.hasProcById(proc))
            mSlots[1].mState |= mask;
        if (mSlots[2].mBombLink.hasProcById(proc))
            mSlots[2].mState |= mask;
    } else {
        if (mSlots[0].mBombLink.hasProcById(proc))
            mSlots[0].mState &= ~mask;
        if (mSlots[1].mBombLink.hasProcById(proc))
            mSlots[1].mState &= ~mask;
        if (mSlots[2].mBombLink.hasProcById(proc))
            mSlots[2].mState &= ~mask;
    }
}

void RuneMgr::RemoteBombSlotsMaybe::attachRemoteBombToActor(ksys::act::BaseProc* proc,
                                                            const ksys::act::BaseProcLink& link) {
    if (mSlots[0].mBombLink.hasProcById(proc)) {
        mSlots[0].mAttachLink = link;
        mSlots[0].mState |= 0x10;
    }
    if (mSlots[1].mBombLink.hasProcById(proc)) {
        mSlots[1].mAttachLink = link;
        mSlots[1].mState |= 0x10;
    }
    if (mSlots[2].mBombLink.hasProcById(proc)) {
        mSlots[2].mAttachLink = link;
        mSlots[2].mState |= 0x10;
    }
}

void RuneMgr::RemoteBombSlotsMaybe::detachRemoteBomb(ksys::act::BaseProc* proc) {
    if (mSlots[0].mBombLink.hasProcById(proc)) {
        mSlots[0].mAttachLink.reset();
        mSlots[0].mState &= static_cast<u8>(~0x10);
    }
    if (mSlots[1].mBombLink.hasProcById(proc)) {
        mSlots[1].mAttachLink.reset();
        mSlots[1].mState &= static_cast<u8>(~0x10);
    }
    if (mSlots[2].mBombLink.hasProcById(proc)) {
        mSlots[2].mAttachLink.reset();
        mSlots[2].mState &= static_cast<u8>(~0x10);
    }
}

}  // namespace uking
