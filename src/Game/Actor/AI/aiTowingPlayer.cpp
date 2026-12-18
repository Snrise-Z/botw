#include "Game/Actor/AI/aiTowingPlayer.h"

#include <limits>
#include <prim/seadSafeString.h>

#include "Game/Actor/AI/aiMessageSenderTowingReleaseMaybe.h"
#include "Game/Actor/AI/aiMessageSenderWakeBoardCrashMaybe.h"
#include "Game/Actor/Camera/actCamera.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actCameraActorHolder.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/Attention/actActorAttention.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/Framework/frmSeadController.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/RigidBody/physRigidBodySet.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

TowingPlayer::TowingPlayer(const InitArg& arg)
    : Towing(arg), mWakeBoardCrashSender(*mActor), mTowingReleaseSender(*mActor),
      mMessageTransceiver(static_cast<ksys::MessageTransceiverTxOnly::IHandler*>(mActor)) {}

TowingPlayer::~TowingPlayer() = default;

bool TowingPlayer::init_(sead::Heap* heap) {
    return Towing::init_(heap);
}

void TowingPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    mReleased = false;
    mCheckPlayerStateTimer.reset(*mCheckPlayerStateDef_s);
    mInterruptTimer.reset(*mInterruptDef_s);

    auto* set = mActor->getPhysics()->findBodyGroupByName(sead::SafeString("Atk"));
    if (set && !set->getRigidBodies().isEmpty() && set->getRigidBody(0))
        set->getRigidBody(0)->setContactLayer(ksys::phys::ContactLayer::SensorAttackPlayer);

    if (auto* attention = mActor->getAttention())
        attention->disableAllClients();

    Towing::enter_(params);
}

void TowingPlayer::leave_() {
    auto* set = mActor->getPhysics()->findBodyGroupByName(sead::SafeString("Atk"));
    if (set && !set->getRigidBodies().isEmpty() && set->getRigidBody(0))
        set->getRigidBody(0)->setContactLayer(ksys::phys::ContactLayer::SensorNoHit);

    if (mActor->getRootAi()->getNewChildIdx() == 0)
        return;

    if (!mReleased) {
        mWakeBoardCrashSender.sendMessageToProcLink(&act::PlayerInfo::getSomeProcLink(), true);
    }

    if (auto* attention = mActor->getAttention()) {
        attention->enableAllClients();
        ksys::act::disableAttClient(mActor, "Hang");
    }

    Towing::leave_();
}

void TowingPlayer::loadParams_() {
    Towing::loadParams_();
    getStaticParam(&mInterruptDef_s, "InterruptDef");
    getStaticParam(&mCheckPlayerStateDef_s, "CheckPlayerStateDef");
}

void TowingPlayer::updateExtra() {}

// NON_MATCHING: clang lays the dash-state update block into the branch that reaches it and uses a
// conditional select for the speed comparison, so the block is not duplicated at the end of the
// function; the states written are identical.
void TowingPlayer::calc_() {
    ksys::act::ActorLinkConstDataAccess player;
    ksys::act::acquireActor(&act::PlayerInfo::instance()->getPlayerLink(), &player);
    if (!player.hasProc()) {
        Towing::calc_();
        return;
    }

    auto* as_list = mActor->getASListIfValid();
    if (as_list && !as_list->isObjectState(0x42, 0xa)) {
        mInterruptTimer.update();
        if (mInterruptTimer.value <= std::numeric_limits<f32>::epsilon() && !mReleased) {
            mTowingReleaseSender.sendMessageToProcLink(&act::PlayerInfo::getSomeProcLink(), true);
            mReleased = true;
        }
    } else {
        mInterruptTimer.reset(*mInterruptDef_s);
    }

    if (mCheckPlayerStateTimer.value > std::numeric_limits<f32>::epsilon()) {
        mCheckPlayerStateTimer.update();
    }
    if (mCheckPlayerStateTimer.value <= std::numeric_limits<f32>::epsilon() &&
        !act::PlayerBase::isRidingSandSeal(player) && !mReleased) {
        mReleased = true;
    }

    if (mReleased) {
        mTurnSpeed = 0.0f;
        mTurnRate = 0.0f;
        Towing::calc_();
        return;
    }

    auto* controller = ksys::frm::SeadController::getInstance();
    if (act::PlayerBase::isRidingSandSeal(player)) {
        mTurnSpeed = controller->getLeftStick().x;
        mTurnRate = controller->getLeftStick().y;
    }

    f32 distance = *mSandCheckLength_s;
    s32 air_wall = 0;
    checkAirWallDistance(&distance, &air_wall);

    if (air_wall == 1) {
        if ((mTurnSpeed <= 0.1f && mTurnSpeed >= -0.1f) || distance <= 5.0f)
            mTurnSpeed = 1.5f;
        if (distance <= 7.5f)
            mTurnRate = -1.0f;
    } else if (air_wall == 2) {
        if ((mTurnSpeed <= 0.1f && mTurnSpeed >= -0.1f) || distance <= 5.0f)
            mTurnSpeed = -1.5f;
        if (distance <= 7.5f)
            mTurnRate = -1.0f;
    }

    if (distance >= *mSandCheckLength_s) {
        if ((controller->getTrigMask() & 1) && canDash()) {
            mDashState = 1;
        } else if (mTurnRate >= -0.5f) {
            if (mDashState == 5) {
                mDashState = 0;
            } else if (mDashState == 4) {
                if (mSpeed > *mStandardSpeed_s)
                    mDashState = 3;
                else
                    mDashState = 0;
            }
        } else {
            mDashState = 4;
        }
    } else {
        mTurnRate = -1.0f;
        if (distance > 5.0f)
            mDashState = 4;
        else
            mDashState = 5;
    }

    if (canDash()) {
        const ksys::MessageType type(0x8000027);
        if (auto* info = act::PlayerInfo::instance()) {
            ksys::act::ActorLinkConstDataAccess accessor;
            ksys::act::acquireActor(&info->getPlayerLink(), &accessor);
            if (accessor.hasProc()) {
                mMessageTransceiver.sendMessage(*accessor.getMessageTransceiverId(), type, nullptr,
                                                true);
            }
        }
    }

    sendSandSealCameraMessages();
    Towing::calc_();
}

// NON_MATCHING: clang places the message type temporary for the sendMessage call four bytes lower
// on the stack; the messages sent are identical.
void TowingPlayer::sendSandSealCameraMessages() {
    ksys::act::ActorLinkConstDataAccess player;
    ksys::act::acquireActor(&act::PlayerInfo::instance()->getPlayerLink(), &player);

    if (player.hasProc() && !act::PlayerBase::isRidingSandSeal(player))
        return;

    const bool is_sp = mActor->getName().findIndex(sead::SafeString("SP")) != -1;
    ksys::MessageType type(is_sp ? 0x8800003 : 0x8800002);

    ksys::act::ActorLinkConstDataAccess camera;
    act::acquireCameraActor(camera);
    if (!camera.hasProc())
        return;

    act::Camera::setSunazarashiTurnParam(camera, &mTowingParam);
    mMessageTransceiver.sendMessage(*camera.getMessageTransceiverId(), type, nullptr, true);

    if (mDashState == 1 || hasDashTimerEnded()) {
        type = ksys::MessageType(0x8800004);
        mMessageTransceiver.sendMessage(*camera.getMessageTransceiverId(), type, nullptr, true);
    }
}

}  // namespace uking::ai
