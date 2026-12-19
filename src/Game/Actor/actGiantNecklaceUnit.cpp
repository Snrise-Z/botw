#include "Game/Actor/actGiantNecklaceUnit.h"

#include <gsys/gsysModel.h>
#include <math/seadSphere.h>
#include <math/seadVector.h>
#include <prim/seadFormatPrint.h>
#include "Game/Actor/AI/aiMessageSenderDropNecklacePart.h"
#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Damage/actDamageInfoMgr.h"
#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/ActorSystem/Profiles/actWeaponBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageAck.h"

namespace uking::act {

/// The message that uking::ai::MessageSenderDropNecklacePart sends to the necklace parts.
static constexpr u32 cDropPartMessageType = 0x080000ab;

/// The message the giant sends to its parts actor when the necklace unit is left.
static constexpr u32 cPartsActorLeaveMessageType = 0x0300000d;

// NON_MATCHING: the message type temporary is assigned a different stack slot; the logic and
// every call are identical.
void GiantNecklaceUnit::leave() {
    DamageInfoMgr::instance()->getProcLinks().releaseActor(mActor);

    if (mPartsActorLink.hasProc()) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mPartsActorLink, &accessor);
        mActor->sendMessageMaybe(*accessor.getMessageTransceiverId(),
                                 ksys::MessageType(cPartsActorLeaveMessageType), nullptr, false);
    }

    if (mPartsActorHandle.isAllocatedOrFailed())
        mPartsActorHandle.deleteProc();

    if (auto* actor = getPartsActor(0))
        actor->deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes, so the stack frame is 0x30 bytes larger and the locals
// are placed at different offsets; the names that are built and the calls that are made are
// identical.
ksys::act::Actor* GiantNecklaceUnit::getPartsActor(u32 idx) {
    auto* parts = mActor->getPartsActorList();
    if (!parts)
        return nullptr;

    sead::FixedSafeString<64> name;
    {
        sead::StringCutOffPrintFormatter formatter(&name);
        formatter << "Necklace%d", idx;
        formatter.flush();
    }

    auto* proc = ksys::act::getActorPartsActor(parts, name).getProc(nullptr, mActor);
    return sead::DynamicCast<ksys::act::Actor>(proc);
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes, and the compiler merges the five formatter temporaries
// of the loop into a single stack slot; the generated parameter names, the members written and
// the order of the calls are identical.
void GiantNecklaceUnit::loadParams(const ksys::act::ai::ActionBase* ai) {
    sead::FixedSafeString<64> name;
    for (u32 i = 0; i < 3; ++i) {
        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "NecklaceTgtName%d", i;
            formatter.flush();
        }
        ai->getStaticParam(&mParts[i].mTargetName, name);

        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "NecklaceWeaponIdx%d", i;
            formatter.flush();
        }
        ai->getStaticParam(&mParts[i].mWeaponIdx, name);

        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "NecklaceClothParticleIdx%d", i;
            formatter.flush();
        }
        ai->getStaticParam(&mParts[i].mClothParticleIdx, name);

        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "NecklaceClothParticle2Idx%d", i;
            formatter.flush();
        }
        ai->getStaticParam(&mParts[i].mClothParticle2Idx, name);

        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "ObjNecklaceClothParticleIdx%d", i;
            formatter.flush();
        }
        ai->getStaticParam(&mParts[i].mObjClothParticleIdx, name);
    }

    ai->getStaticParam(&mDefaultWeaponParticleRadius_s, "DefaultWeaponParticleRadius");
    ai->getStaticParam(&mClothObjName_s, "NecklaceClothObjName");
    ai->getMapUnitParam(&mGiantNecklaceActorName_m, "GiantNecklaceActorName");
    ai->getMapUnitParam(&mActiveSaveFlag_m, "GiantNecklaceActiveSaveFlag");
    ai->getMapUnitParam(&mNoCreateSaveFlag_m, "GiantNecklaceNoCreateSaveFlag");
}

// NON_MATCHING: one more callee-saved register is used (the frame is 0x10 bytes larger) and the
// address of the receiver is not kept in a register for the whole function, so the stack slots of
// the temporary accessor and the loop variable differ; the logic, the calls and the order in
// which they are made are identical.
bool GiantNecklaceUnit::handleMessage(const ksys::Message& message) {
    // The following is what MessageReceiverDropNecklacePart::receive does; the original inlines
    // it into this function.
    if (message.getType().value != cDropPartMessageType)
        return false;

    auto* payload = static_cast<LockedProcLink*>(message.getUserData());
    if (!payload)
        return false;

    payload->mLock.lock();
    mDropReceiver.mTargetLink = payload->mLink;
    payload->mLock.unlock();
    mDropReceiver.mReceived = true;
    mDropReceiver.mSource = message.getSource();

    // The part actor that sent the message no longer holds its part, so clear its parts link.
    if (auto* parts = mActor->getPartsActorList()) {
        for (auto& entry : *parts) {
            auto& link = entry->mLink;
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&link, &accessor);
            const auto* id = accessor.getMessageTransceiverId();
            if (id->queue_id == mDropReceiver.mSource.queue_id &&
                id->id == mDropReceiver.mSource.id) {
                link.reset();
                break;
            }
        }
    }

    mDropReceiver.mReceived = false;
    mDropReceiver.mLink.reset();
    // Bind to a base reference so the resetPayload() call stays virtual, as in the original.
    MessageReceiverLink& receiver = mDropReceiver;
    receiver.resetPayload();
    return true;
}

bool GiantNecklaceUnit::handleAck(const ksys::MessageAck& ack) {
    u32 idx;
    if (mPartSenders[0]->handleAck(ack))
        idx = 0;
    else if (mPartSenders[1]->handleAck(ack))
        idx = 1;
    else if (mPartSenders[2]->handleAck(ack))
        idx = 2;
    else
        return false;

    resetPartsLink(idx);
    return true;
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes, so the stack frame is 0x20 bytes larger and the locals
// are placed at different offsets; the name that is built and the calls that are made are
// identical.
bool GiantNecklaceUnit::resetPartsLink(u32 idx) {
    auto* parts = mActor->getPartsActorList();
    if (!parts)
        return false;

    sead::FixedSafeString<64> name;
    {
        sead::StringCutOffPrintFormatter formatter(&name);
        formatter << "Necklace%d", idx;
        formatter.flush();
    }

    return ksys::act::resetActorPartsActor(parts, name);
}

void GiantNecklaceUnit::drop(u32 idx) {
    auto* weapon = uking::ai::getEquippedWeaponChecked(mActor, *mParts[idx].mWeaponIdx);
    if (weapon) {
        sead::Vector3f pos(0.0f, -0.1f, 0.0f);
        uking::ai::combatActorDropWeapon(mActor, &pos, *mParts[idx].mWeaponIdx, true, false,
                                         nullptr, false);
        return;
    }

    if (auto* actor = getPartsActor(idx))
        mPartSenders[idx]->sendMessageToActor(*actor, true);
}

// NON_MATCHING: @a actor is dead in the original as well; only its type (a pointer, which is
// passed in the same register as the pointer-valued parameter) could not be recovered.
f32 GiantNecklaceUnit::getWeaponParticleRadius(ksys::act::Actor* actor, u32 idx) {
    (void)actor;

    auto* weapon = uking::ai::getEquippedWeaponChecked(mActor, *mParts[idx].mWeaponIdx);
    gsys::Model* model;
    if (weapon) {
        if (weapon->getProfile() != "Weapon")
            return *mDefaultWeaponParticleRadius_s;
        model = weapon->getModel();
        if (!model)
            return 0.0f;
    } else {
        auto* parts_actor = getPartsActor(idx);
        if (!parts_actor)
            return 0.0f;
        model = parts_actor->getModel();
        if (!model)
            return 0.0f;
    }

    sead::Sphere<sead::Vector3f> sphere(sead::Vector3f::zero, 0.0f);
    model->getBoundSphere(&sphere);
    return sphere.getRadius();
}

}  // namespace uking::act
