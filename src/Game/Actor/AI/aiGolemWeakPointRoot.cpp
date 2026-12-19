#include "Game/Actor/AI/aiGolemWeakPointRoot.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/System/actSensorAttackInfo.h"
#include "Game/Actor/System/actTgtSensor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message type sent by MessageSenderDropOre.
static constexpr u32 cMessageTypeDropOre = 0x080000aa;

GolemWeakPointRoot::GolemWeakPointRoot(const InitArg& arg)
    // The filter entry's callback is the ContactFilter that vetoes hits.
    : WeakPointRoot(arg), mTgtHitFilter{{}, &mContactFilter, nullptr} {}

GolemWeakPointRoot::~GolemWeakPointRoot() {
    deleteSleepingMilestoneDropActors();
}

bool GolemWeakPointRoot::init_(sead::Heap* heap) {
    if (!WeakPointRoot::init_(heap))
        return false;

    createMilestoneDropActors();
    mDropActorIdx = 0;
    return true;
}

void GolemWeakPointRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    WeakPointRoot::enter_(params);

    mActor->getMtx().getTranslation(mDropPos);
    uking::act::addTgtHitFilter(mActor, &mContactFilter);

    auto* proc = mOwnerActorLink.getProc(nullptr, mActor);
    if (auto* base = sead::DynamicCast<ksys::act::BaseProc>(proc))
        mActor->setModelOpacity(static_cast<ksys::act::Actor*>(base)->getModelOpacity());
}

void GolemWeakPointRoot::calc_() {
    WeakPointRoot::calc_();

    if (auto* info = uking::act::getCurrentDamageAttackInfo(mActor))
        mDropPos = info->mPosition;

    if (mDropOreReceiver.mReceived) {
        mDropOreReceiver.mReceived = false;
        mDropOreReceiver.mLink.reset();
        // Keep the virtual dispatch: resetPayload() is overridden by the concrete receiver.
        auto* receiver = static_cast<uking::act::MessageReceiverLink*>(&mDropOreReceiver);
        receiver->resetPayload();

        sead::Matrix34f mtx;
        mtx.makeIdentity();
        mtx.setTranslation(mDropPos);
        placeMilestoneDropActor(mDropActorIdx, mtx);
        ++mDropActorIdx;
    }

    auto* proc = mOwnerActorLink.getProc(nullptr, nullptr);
    if (auto* base = sead::DynamicCast<ksys::act::BaseProc>(proc)) {
        auto* actor = static_cast<ksys::act::Actor*>(base);
        if (uking::act::hasAttackInfo(actor)) {
            const s32 num = uking::act::getNumAttackInfo(actor);
            for (s32 i = 0; i < num; ++i) {
                auto* info = uking::act::getAttackInfo(actor, i);
                if (!info || !ksys::act::isPlayerProfile(&info->mProcLink))
                    continue;

                mActor->setModelOpacity(actor->getModelOpacity());
                if (auto* body = mActor->getMainBody()) {
                    body->enableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
                    body->enableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
                }
                return;
            }
        }

        mActor->setModelOpacity(actor->getModelOpacity());
    }

    auto& player_link = uking::act::PlayerInfo::getSomeProcLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&player_link, &accessor);
    if (!uking::act::PlayerBase::checkAttachedTargetActorFlagsMaybe(accessor)) {
        if (auto* body = mActor->getMainBody()) {
            body->disableContactLayer(ksys::phys::ContactLayer::EntityPlayer);
            body->disableContactLayer(ksys::phys::ContactLayer::EntityRagdoll);
        }
    }
}

void GolemWeakPointRoot::leave_() {
    WeakPointRoot::leave_();
    uking::act::removeTgtHitFilter(mActor, &mContactFilter);
}

bool GolemWeakPointRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cMessageTypeDropOre) {
        mDropOreReceiver.mReceived = true;
        mDropOreReceiver.mSource = message.getSource();
        return true;
    }

    return WeakPointRoot::handleMessage_(message);
}

bool GolemWeakPointRoot::createMilestoneDropActors() {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (!ksys::act::acquireActor(&mOwnerActorLink, &accessor))
        return false;

    const sead::SafeString table_name = "Milestone";
    for (s32 i = 0; i < 3; ++i) {
        const sead::SafeString& name = golemWeakPointGetOneDrop(accessor, table_name);
        auto* actor = ksys::act::ActorCreator::instance()->createActor(
            name.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(), nullptr, true,
            false);
        if (!actor)
            continue;

        mMilestoneDropActorLinks[i].acquire(actor, false);
    }

    return true;
}

void GolemWeakPointRoot::deleteSleepingMilestoneDropActors() {
    for (s32 i = 0; i < 3; ++i) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mMilestoneDropActorLinks[i], &accessor);
        if (!accessor.hasProc() || !accessor.isStateSleep())
            continue;

        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    }
}

void GolemWeakPointRoot::placeMilestoneDropActor(s32 index, const sead::Matrix34f& mtx) {
    if (index < 0 || index > 2)
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mMilestoneDropActorLinks[index], &accessor);
    if (!accessor.hasProc() || !accessor.isStateSleep())
        return;

    accessor.setProperties(mtx, nullptr, nullptr, nullptr, false, 0, -1);
}

void GolemWeakPointRoot::loadParams_() {
    WeakPointRoot::loadParams_();
}

}  // namespace uking::ai
