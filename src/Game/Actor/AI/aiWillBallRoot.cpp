#include "Game/Actor/AI/aiWillBallRoot.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/MagneComponent.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actBullet.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message 0x03000007: received when the ball is no longer operated and should go back to sleep.
static constexpr u32 cSleepMessageType = 0x03000007;

// NON_MATCHING: clang merges the receiver's and the AI's adjacent zero-initialisation stores into
// different 8-byte groups than the original did.
WillBallRoot::WillBallRoot(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the two receiver link reset addresses are recomputed instead of being kept in a
// saved register, so one fewer callee-saved register is used.
WillBallRoot::~WillBallRoot() = default;

bool WillBallRoot::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the address of mTargetLink is computed after instead of before the call to
// PlayerInfo::getSomeProcLink(); a scheduling difference only.
void WillBallRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    _174 = false;
    mIsMinimized = false;

    mCallCancelMaybe.mReceived = false;
    mCallCancelMaybe.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mCallCancelMaybe;
        receiver.resetPayload();
    }

    mBallOperateMaybe.reset();
    {
        uking::act::MessageReceiverLink& receiver = mBallOperateMaybe;
        receiver.resetPayload();
    }

    if (getActor()->getRootAi()->getI() == 6) {
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAware);
        getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);

        mTargetLink = uking::act::PlayerInfo::getSomeProcLink();
        if (mTargetLink.hasProc()) {
            const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
            changeToPsychicReceive(0, actor_pos, *mCount_m);
        } else {
            changeChild("待機");
        }
    } else {
        changeChild("待機");
    }

    if (auto* chemical = getActor()->getChemicalStuff())
        chemical->mLightningStrikeTimer = 0.0f;

    mMagneLightningTime = static_cast<f32>(*mMagneLightningTime_s);
}

void WillBallRoot::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WillBallRoot::changeToPsychicReceive(s32 command, const sead::Vector3f& base_pos,
                                          s32 wait_time) {
    mCallCancelMaybe.mReceived = false;
    mCallCancelMaybe.mLink.reset();
    {
        uking::act::MessageReceiverLink& receiver = mCallCancelMaybe;
        receiver.resetPayload();
    }

    // The target's matrix is looked up but its position is not used; the base position comes from
    // the ball-operate message instead.
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mTargetLink, &accessor);
    accessor.getActorMtx();

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(mTargetLink, "TargetActor", -1);
    pack.addVec3(base_pos, "BasePos", -1);
    pack.addInt(wait_time, "WaitTime", -1);
    pack.addInt(command, "Command", -1);
    changeChild("念受信", &pack);
}

// NON_MATCHING: the actor position is kept in floating point registers instead of general purpose
// registers and the distance temporaries are allocated differently; a register allocation and
// instruction scheduling difference only.
void WillBallRoot::calc_() {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    auto* magne = getActor()->getMagneComponent();
    const bool is_magne_grabbed = magne && magne->isMagneGrabbed();

    if (*mIsExplode_s && !isCurrentChild("落雷")) {
        // While the lightning timer is minimized, keep it from running out as long as the ball's
        // owner stays close to the ball.
        if (mIsMinimized) {
            if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(getActor())) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&bullet->mOwnerLink, &accessor);
                const sead::Vector3f owner_pos = accessor.getActorMtx().getTranslation();
                if ((owner_pos - actor_pos).length() < *mLightningTimeMinimizeDist_s) {
                    mIsMinimized = false;
                    if (mMagneLightningTime < static_cast<f32>(*mMinimizedTime_s))
                        mMagneLightningTime = static_cast<f32>(*mMinimizedTime_s);
                }
            }
        }

        if ((mIsMinimized || !is_magne_grabbed) && *mMagneLightningTime_s >= 1) {
            ksys::Timer::update(&mMagneLightningTime, -1.0f);
            if (mMagneLightningTime < 0.0f) {
                changeChild("落雷");
                return;
            }
        }

        // Trigger a lightning immediately if something hits the ball.
        if (uking::act::hasBodyHitsForActor(getActor(), false)) {
            if (auto* hit = uking::act::getBodyHit(getActor(), 0)) {
                if (ksys::act::isPlayerProfile(&hit->mLink)) {
                    if (!is_magne_grabbed) {
                        changeChild("落雷");
                        return;
                    }
                } else if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(getActor())) {
                    if (bullet->mOwnerLink == hit->mLink) {
                        changeChild("落雷");
                        return;
                    }
                }
            }
        }

        // In standby, the ball can be struck immediately once the owner is within range; otherwise
        // the timer is minimized while the owner is close.
        if (isCurrentChild("待機")) {
            if (auto* bullet = sead::DynamicCast<uking::act::Bullet>(getActor())) {
                ksys::act::ActorLinkConstDataAccess accessor;
                ksys::act::acquireActor(&bullet->mOwnerLink, &accessor);
                const sead::Vector3f owner_pos = accessor.getActorMtx().getTranslation();

                const sead::Vector2f delta(owner_pos.x - actor_pos.x, owner_pos.z - actor_pos.z);
                if (delta.length() < *mImmidiateLightningXZ_s) {
                    if (sead::Mathf::abs(actor_pos.y - owner_pos.y) < *mImmidiateLightningY_s) {
                        changeChild("落雷");
                        return;
                    }
                }

                if (!mIsMinimized &&
                    (owner_pos - actor_pos).length() < *mLightningTimeMinimizeDist_s) {
                    mIsMinimized = true;
                    if (mMagneLightningTime > static_cast<f32>(*mMinimizedTime_s))
                        mMagneLightningTime = static_cast<f32>(*mMinimizedTime_s);
                }
            }
        }
    }

    // Grabbed by magnesis while not in standby: go back to standby and drop the ball-operate data.
    if (is_magne_grabbed && !isCurrentChild("待機")) {
        mBallOperateMaybe.reset();
        {
            uking::act::MessageReceiverLink& receiver = mBallOperateMaybe;
            receiver.resetPayload();
        }
        changeChild("待機");
        return;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        changeChild("待機");
    } else if (child->isChangeable()) {
        if (isCurrentChild("待機")) {
            if (mBallOperateMaybe.mReceived) {
                mTargetLink = mBallOperateMaybe.mOwnerLink;
                changeToPsychicReceive(mBallOperateMaybe.mCommand, mBallOperateMaybe.mBallPos,
                                       mBallOperateMaybe.mWaitTime);

                mBallOperateMaybe.reset();
                uking::act::MessageReceiverLink& receiver = mBallOperateMaybe;
                receiver.resetPayload();
            }
        } else if (mCallCancelMaybe.mReceived || !mTargetLink.hasProc()) {
            changeChild("待機");
        }
    }

    if (isCurrentChild("念受信")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&mTargetLink, &accessor);
        const sead::Vector3f target_pos = accessor.getActorMtx().getTranslation();
        child->setDynamicParam(target_pos, "TargetPos");
    }
}

void WillBallRoot::loadParams_() {
    getStaticParam(&mMagneLightningTime_s, "MagneLightningTime");
    getStaticParam(&mMinimizedTime_s, "MinimizedTime");
    getStaticParam(&mImmidiateLightningXZ_s, "ImmidiateLightningXZ");
    getStaticParam(&mImmidiateLightningY_s, "ImmidiateLightningY");
    getStaticParam(&mImmidiateLightningXZTarget_s, "ImmidiateLightningXZTarget");
    getStaticParam(&mImmidiateLightningYTarget_s, "ImmidiateLightningYTarget");
    getStaticParam(&mLightningTimeMinimizeDist_s, "LightningTimeMinimizeDist");
    getStaticParam(&mIsExplode_s, "IsExplode");
    getMapUnitParam(&mCount_m, "Count");
}

// NON_MATCHING: the mask of the call-cancel receive result is emitted on its own return path
// instead of once in the shared function epilogue, which shifts the epilogue and the branches to
// it; the logic is identical.
bool WillBallRoot::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cSleepMessageType) {
        getActor()->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        return true;
    }

    if (!isCurrentChild("待機"))
        return mCallCancelMaybe.receive(message) & 1;

    if (mBallOperateMaybe.mReceived)
        return false;

    auto* magne = getActor()->getMagneComponent();
    if (magne && magne->isMagneGrabbed())
        return false;

    if (!(mBallOperateMaybe.receive(message) & 1))
        return false;

    if (mBallOperateMaybe.mCommand == 2 || mBallOperateMaybe.mCommand == 3) {
        mBallOperateMaybe.reset();
        uking::act::MessageReceiverLink& receiver = mBallOperateMaybe;
        receiver.resetPayload();
        return false;
    }

    return true;
}

}  // namespace uking::ai
