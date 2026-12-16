#include "Game/Actor/AI/aiEquipStand.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Attention/actAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

/// Passed as the first argument of the debug text calls in calc_(); its meaning is not known yet.
const u32 sNoDrawFlags = 0;

}  // namespace

EquipStand::EquipStand(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EquipStand::~EquipStand() {
    if (!mDisplayChildLink.mProcLink.hasProc())
        return;

    ksys::act::ActorLinkConstDataAccess accessor;
    if (ksys::act::acquireActor(&mDisplayChildLink.mProcLink, &accessor))
        accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
}

bool EquipStand::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: only register allocation and instruction scheduling differ. The original keeps
// the attention key name in a different callee-saved register than this build does, and it
// computes the address of the second attention key before the first disableAttClient() call
// instead of between the two calls.
void EquipStand::enter_(ksys::act::ai::InlineParamPack* params) {
    *static_cast<uking::ActorLink**>(mEquipDisplayChild_a) = &mDisplayChildLink;

    ksys::act::disableAllAttClients(mActor);

    mIsDisplayRequested = false;
    const bool is_occupied = uking::act::isEquipStandSlotOccupied(*mEquipStandSlot_m);

    clearAttentionState();

    auto* actor = mActor;
    ksys::act::disableAttClient(actor, mTakeOutAttKey_s);
    if (is_occupied) {
        ksys::act::disableAttClient(actor, mDisplayAttKey_s);
        changeChild("飾り生成");
    } else {
        ksys::act::enableAttClient(actor, mDisplayAttKey_s);
        changeChild("待機");
    }

    mAttentionBinder.mActionCode = ksys::act::AttActionCode::PickUp;
}

void EquipStand::leave_() {
    *static_cast<uking::ActorLink**>(mEquipDisplayChild_a) = nullptr;
}

// NON_MATCHING: only register allocation, instruction scheduling and the layout of the
// if-chains differ (the original tests the child's flags in a different order and reloads some
// members at different points); every call, load and store is otherwise the same as the
// original.
void EquipStand::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("待機")) {
        if (!mIsDisplayRequested)
            return;

        ksys::act::BaseProc* held;
        {
            ksys::act::ActorLinkConstDataAccess accessor;
            uking::act::PlayerInfo::getPlayerMaybe(&accessor);
            held = uking::act::PlayerBase::getHeldEquipmentActorMaybe(accessor);
        }

        if (!held) {
            drawDebugTextMaybe(&sNoDrawFlags, mActor->getMtx().getTranslation(),
                               sead::Color4f(1.0f, 1.0f, 1.0f, 1.0f), 90,
                               "かざる装備を持っていません", 2.0f);
            clearAttentionState();
            return;
        }

        if (!uking::act::isWeaponEquipStandReadyMaybe(held, *mEquipStandSlot_m)) {
            drawDebugTextMaybe(&sNoDrawFlags, mActor->getMtx().getTranslation(),
                               sead::Color4f(1.0f, 1.0f, 1.0f, 1.0f), 90,
                               "なにを飾ろうとしているのだ", 2.0f);
            clearAttentionState();
            return;
        }

        clearAttentionState();
        auto* actor = mActor;
        ksys::act::disableAttClient(actor, mTakeOutAttKey_s);
        ksys::act::disableAttClient(actor, mDisplayAttKey_s);
        changeChild("飾る");
        return;
    }

    if (isCurrentChild("飾る")) {
        if (child->isFinished() || child->isFailed()) {
            clearAttentionState();
            auto* actor = mActor;
            ksys::act::enableAttClient(actor, mTakeOutAttKey_s);
            ksys::act::disableAttClient(actor, mDisplayAttKey_s);
            changeChild("飾り待機");
        }
        return;
    }

    if (isCurrentChild("飾り待機")) {
        if (!mAttentionBinder.mReceived || mAttentionBinder.mTriggeredGetItemDemo ||
            mAttentionBinder.mHandledForSaleMessage)
            return;

        clearAttentionState();
        auto* actor = mActor;
        ksys::act::disableAttClient(actor, mTakeOutAttKey_s);
        ksys::act::disableAttClient(actor, mDisplayAttKey_s);
        changeChild("飾りゲット");
        return;
    }

    if (isCurrentChild("飾り生成")) {
        if (child->isFinished() || child->isFailed()) {
            clearAttentionState();
            auto* actor = mActor;
            ksys::act::enableAttClient(actor, mTakeOutAttKey_s);
            ksys::act::disableAttClient(actor, mDisplayAttKey_s);
            changeChild("飾り待機");
        }
        return;
    }

    if (isCurrentChild("飾りゲット")) {
        if (child->isFinished() || child->isFailed()) {
            clearAttentionState();
            auto* actor = mActor;
            ksys::act::disableAttClient(actor, mTakeOutAttKey_s);
            ksys::act::enableAttClient(actor, mDisplayAttKey_s);
            changeChild("待機");
        }
    }
}

// NON_MATCHING: only register allocation and instruction scheduling differ. The original keeps
// the attention key name in a different callee-saved register and computes the address of the
// second attention key before the first disableAttClient() call.
bool EquipStand::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("待機")) {
        if (message.getType().value == static_cast<u32>(ksys::act::AttActionCode::Display) ||
            message.getType().value == static_cast<u32>(ksys::act::AttActionCode::DisplayBow) ||
            message.getType().value == static_cast<u32>(ksys::act::AttActionCode::DisplayShield)) {
            mIsDisplayRequested = true;
            return true;
        }
        return false;
    }

    if (!isCurrentChild("飾り待機"))
        return false;

    if (message.getType().value != static_cast<u32>(ksys::act::AttActionCode::PickUp))
        return false;

    if (!uking::act::isEquipStandSlotOccupied(*mEquipStandSlot_m)) {
        mDisplayChildLink.mProcLink.reset();
        clearAttentionState();
        auto* actor = mActor;
        ksys::act::disableAttClient(actor, mTakeOutAttKey_s);
        ksys::act::disableAttClient(actor, mDisplayAttKey_s);
        changeChild("飾りゲット");
        return true;
    }

    auto* proc = mDisplayChildLink.mProcLink.getProc(nullptr, nullptr);
    auto* actor = sead::DynamicCast<ksys::act::Actor>(proc);
    // The original checks the actor's RTTI a second time before forwarding the message.
    if (!actor || !sead::IsDerivedFrom<ksys::act::Actor>(actor))
        return false;

    return uking::ai::handleGetItemMessage(message, &mAttentionBinder, mActor, actor);
}

void EquipStand::loadParams_() {
    getStaticParam(&mDisplayAttKey_s, "DisplayAttKey");
    getStaticParam(&mTakeOutAttKey_s, "TakeOutAttKey");
    getMapUnitParam(&mEquipStandSlot_m, "EquipStandSlot");
    getAITreeVariable(&mEquipDisplayChild_a, "EquipDisplayChild");
}

}  // namespace uking::ai
