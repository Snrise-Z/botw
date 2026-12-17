#include "Game/Actor/AI/aiEnemyFortressWait.h"

#include <prim/seadRuntimeTypeInfo.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorInstParams.h"
#include "Game/Actor/actNoticedActorLinks.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorCreator.h"
#include "KingSystem/ActorSystem/actActorHeapUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actAiParam.h"

namespace uking::ai {

namespace {

// Bits of EnemyFortressChatHelper::mFlags.
constexpr u8 cBlockedFlag = EnemyFortressChatHelper::Blocked;
constexpr u8 cEatActiveFlag = EnemyFortressChatHelper::EatActive;
constexpr u8 cEatingFlag = EnemyFortressChatHelper::Eating;
constexpr u8 cStartEatFlags = cEatingFlag | cEatActiveFlag;

/// Noticed-actor link flag used when the owner notices its connected calc child.
constexpr u16 cFellowNoticedFlag = 0x100;

}  // namespace

EnemyFortressWait::EnemyFortressWait(const InitArg& arg)
    : EnemyWaitViewItem(arg), mChatHelper(arg, this) {}

EnemyFortressWait::~EnemyFortressWait() = default;

// NON_MATCHING: the compiler schedules the loads and stores of the creation parameters (the
// position and rotation components) differently and keeps the actor name in a different register;
// the constructed parameters and the created actor are identical.
bool EnemyFortressWait::init_(sead::Heap* heap) {
    if (!EnemyWaitViewItem::init_(heap))
        return false;
    if (!mChatHelper.init(heap))
        return false;

    if (mFortressEatItem_m.isEmpty()) {
        if (!mEatItem_s.isEmpty()) {
            const int fortress_eat_per = *mFortressEatPer_m;
            const int static_eat_per = *mEatPer_s;
            const int eat_per = fortress_eat_per >= 0 ? fortress_eat_per : static_eat_per;

            const int random_per = static_cast<s32>(
                static_cast<u64>(sead::GlobalRandom::instance()->getU32()) * 100 >> 32);
            if (eat_per > random_per) {
                uking::act::ActorInstParams params;
                params->addPosition(mActor->getMtx().getTranslation());
                sead::Vector3f rotation;
                mActor->getMtx().getRotation(rotation);
                params->addRotation(rotation);
                params->addNoDisplay();
                ksys::act::ActorCreator::instance()->requestCreateActor(
                    mEatItem_s.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
                    &mProcHandle, &params, nullptr, 1);
            }
        }
    } else {
        uking::act::ActorInstParams params;
        params->addPosition(mActor->getMtx().getTranslation());
        sead::Vector3f rotation;
        mActor->getMtx().getRotation(rotation);
        params->addRotation(rotation);
        params->addNoDisplay();
        ksys::act::ActorCreator::instance()->requestCreateActor(
            mFortressEatItem_m.cstr(), ksys::act::ActorHeapUtil::instance()->getBaseProcHeap(),
            &mProcHandle, &params, nullptr, 1);
    }

    mEatRequested = false;
    mEatActive = false;
    return true;
}

// NON_MATCHING: the compiler hoists the proc handle's unit load above the item name check and
// orders the two operands of the empty name comparison differently; the branches taken and the
// spawned child are identical.
void EnemyFortressWait::enter_(ksys::act::ai::InlineParamPack* params) {
    mChatHelper.enter();
    mChatHelper.mTargetActorLink = *mTargetActor_d;

    if (mProcHandle.hasProcCreationFailed())
        mProcHandle.deleteProcIfFailed();

    if (mFortressEatItem_m.isEmpty()) {
        if (mProcHandle.getUnit() || mProcHandle.hasFailed() || mProcHandle.isProcReady()) {
            if (isTargetActorShownHappy()) {
                mChatHelper.mFlags |= cStartEatFlags;
                ksys::act::ai::InlineParamPack pack;
                pack.addPointer(&mProcHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle,
                                -1);
                changeChild("食事", &pack);
                return;
            }
        }
    } else if (mProcHandle.getUnit() || mProcHandle.hasFailed() || mProcHandle.isProcReady()) {
        mChatHelper.mFlags |= cStartEatFlags;
        ksys::act::ai::InlineParamPack pack;
        pack.addPointer(&mProcHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle, -1);
        changeChild("食事", &pack);
        return;
    }

    mChatHelper.mFlags &= ~cEatingFlag;
    EnemyWaitViewItem::enter_(params);
}

// NON_MATCHING: the compiler allocates the callee-saved registers differently and tests the
// updateChildState result values in a different order; the branches taken and the side effects
// match the original.
void EnemyFortressWait::calc_() {
    if (mProcHandle.hasProcCreationFailed())
        mProcHandle.deleteProcIfFailed();

    if (isCurrentChild("食事")) {
        mChatHelper.mFlags |= cEatingFlag;

        auto* connected = mActor->getConnectedCalcChild();
        if (sead::IsDerivedFrom<ksys::act::Actor>(connected)) {
            if (auto* links = getEnemyOrNpcNoticedActorLinks(mActor))
                addNoticedActorLinkByActor(links, connected, cFellowNoticedFlag);
        }
    } else {
        mChatHelper.mFlags &= ~cEatingFlag;
    }

    mChatHelper.calc();
    mChatHelper.mTargetActorLink = *mTargetActor_d;

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        mChatHelper.mFlags = mEatActive ? static_cast<u8>(mChatHelper.mFlags | cEatActiveFlag) :
                                          static_cast<u8>(mChatHelper.mFlags & ~cEatActiveFlag);

        const int state = mChatHelper.updateChildState();
        if (state == 1) {
            if (mProcHandle.isProcReady())
                mProcHandle.deleteProc();
            else if (mProcHandle.hasProcCreationFailed())
                mProcHandle.deleteProcIfFailed();
            return;
        }

        if (state == 2) {
            selectReactionChild(false);
            return;
        }

        if (isCurrentChild("食事")) {
            selectReactionChild(false);
            return;
        }
    } else if (child->isChangeable()) {
        const int state = mChatHelper.handleReceivedMessagesMaybe();
        if (state == 3) {
            if (!isCurrentChild("食事") && isTargetActorShownHappy() &&
                (mProcHandle.getUnit() || mProcHandle.hasFailed() || mProcHandle.isProcReady())) {
                mChatHelper.mFlags |= cEatActiveFlag;
                ksys::act::ai::InlineParamPack pack;
                pack.addPointer(&mProcHandle, "IgniteHandle", ksys::AIDefParamType::BaseProcHandle,
                                -1);
                changeChild("食事", &pack);
                return;
            }
        } else if (state == 2) {
            if (!isCurrentChild("食事")) {
                if (isTargetActorShownHappy() &&
                    (mProcHandle.getUnit() || mProcHandle.hasFailed() ||
                     mProcHandle.isProcReady())) {
                    mChatHelper.mFlags |= cEatActiveFlag;
                    ksys::act::ai::InlineParamPack pack;
                    pack.addPointer(&mProcHandle, "IgniteHandle",
                                    ksys::AIDefParamType::BaseProcHandle, -1);
                    changeChild("食事", &pack);
                } else {
                    selectReactionChild(false);
                    return;
                }
            }
        } else {
            if (mProcHandle.isProcReady())
                mProcHandle.deleteProc();
            else if (mProcHandle.hasProcCreationFailed())
                mProcHandle.deleteProcIfFailed();
        }
    }

    if (!isCurrentChild("食事") && (mChatHelper.mFlags & cBlockedFlag) == 0)
        EnemyWaitViewItem::calc_();
}

void EnemyFortressWait::leave_() {
    if (mProcHandle.isProcReady())
        mProcHandle.deleteProc();
    else if (mProcHandle.hasProcCreationFailed())
        mProcHandle.deleteProcIfFailed();

    mChatHelper.leave();
    EnemyWaitViewItem::leave_();
}

void EnemyFortressWait::loadParams_() {
    EnemyWaitViewItem::loadParams_();
    mChatHelper.loadParams();
    getStaticParam(&mEatPer_s, "EatPer");
    getStaticParam(&mEatItem_s, "EatItem");
    getMapUnitParam(&mFortressEatPer_m, "FortressEatPer");
    getMapUnitParam(&mFortressEatItem_m, "FortressEatItem");
}

bool EnemyFortressWait::handleMessage_(const ksys::Message& message) {
    return mChatHelper.handleMessage(message);
}

bool EnemyFortressWait::isChangeable() const {
    if (getCurrentChild()->isChangeable())
        return true;
    return (mChatHelper.mFlags & cBlockedFlag) != 0;
}

void EnemyFortressWait::resetEatState() {
    mEatRequested = true;
    mEatActive = false;
    mChatHelper.mFlags &= ~cEatActiveFlag;
}

// NON_MATCHING: the compiler computes the flag clearing term before the flag setting term and
// swaps the operands of the conditional select; the resulting flags are identical.
void EnemyFortressWait::applyEatRequest() {
    mEatActive = mEatRequested;
    mChatHelper.mFlags = mEatActive ? static_cast<u8>(mChatHelper.mFlags | cEatActiveFlag) :
                                      static_cast<u8>(mChatHelper.mFlags & ~cEatActiveFlag);
}

// NON_MATCHING: the compiler computes the flag clearing term before the flag setting term and
// swaps the operands of the conditional select; the resulting flags are identical.
void EnemyFortressWait::refreshEatState() {
    mEatActive = mEatRequested;
    mChatHelper.mFlags = mEatActive ? static_cast<u8>(mChatHelper.mFlags | cEatActiveFlag) :
                                      static_cast<u8>(mChatHelper.mFlags & ~cEatActiveFlag);
}

}  // namespace uking::ai
