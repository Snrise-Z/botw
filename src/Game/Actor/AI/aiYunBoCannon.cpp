#include "Game/Actor/AI/aiYunBoCannon.h"

#include <gsys/gsysModel.h>
#include <gsys/gsysModelUnit.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/Map/mapObject.h"

namespace uking::ai {

// Defined in this translation unit so that the complete-object destructor is still emitted while
// remaining available for inlining into ~YunBoCannon.
MessageSender8000000::~MessageSender8000000() = default;

// Messages exchanged between the cannon and its cannon ball.
static constexpr u32 cMsgBallReady = 0x0800005e;
static constexpr u32 cMsgHatchOpened = 0x0800005f;
static constexpr u32 cMsgLeaveYunbo = 0x08000060;
static constexpr u32 cMsgFireRequested = 0x08000061;
static constexpr u32 cMsgReset = 0x08000063;
static constexpr u32 cMsgTargetPosition = 0x08000068;

// Messages the cannon sends to the linked cannon ball.
static constexpr u32 cMsgSendLoadStart = 0x08000063;
static constexpr u32 cMsgSendTransform = 0x08000064;
static constexpr u32 cMsgSendTargetPosition = 0x08000065;
static constexpr u32 cMsgSendFire = 0x08000066;

static constexpr u16 cLoadStateMask = 0xff98;

YunBoCannon::YunBoCannon(const InitArg& arg)
    : BigCannon(arg), mSender(&getActor()->getMessageTransceiver()), mBroadCast(*getActor()) {}

YunBoCannon::~YunBoCannon() = default;

bool YunBoCannon::init_(sead::Heap* heap) {
    return BigCannon::init_(heap);
}

// NON_MATCHING: the temporary string passed to search() is set up in a different order; codegen
// only.
void YunBoCannon::enter_(ksys::act::ai::InlineParamPack* params) {
    BigCannon::enter_(params);

    mHoleBoneHandle.search(getActor()->getModel(), "Hole");
    mIsLinked = false;
    mFlags.makeAllZero();
    acquireBroadcastLink();
    mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
    changeChild("待機");
}

bool YunBoCannon::acquireBroadcastLink() {
    ksys::act::Actor* actor = getActor();

    mBroadCast.mPayload.lock.lock();
    mBroadCast.mPayload.link.acquire(actor, false);
    mBroadCast.mPayload.lock.unlock();

    mLink.reset();
    sendMessageToRegistedBroadCastTag(actor, &mBroadCast, &mLink);

    if (mLink.hasProcInCalcState())
        return true;

    mLink.reset();
    return false;
}

// NON_MATCHING: the message sender is addressed differently and one fewer callee-saved register is
// used; codegen only.
void YunBoCannon::sendMessageToLinkedActor(const sead::Matrix34f& mtx, ksys::MessageType type,
                                           bool on_processing_thread) {
    ksys::act::Actor* actor = getActor();
    if (!mLink.hasProc())
        return;

    mLock.lock();
    mSender.mProcLink.acquire(actor, false);
    mMatrix = mtx;
    mLock.unlock();

    mSender.mMessageType = type;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&mLink, &accessor);
    if (accessor.hasProc()) {
        if (on_processing_thread)
            mSender.sendMessageToAccessorOnProcessingThread(accessor, true);
        else
            mSender.sendMessageToAccessor(accessor, true);
    }
}

// NON_MATCHING: instruction scheduling, register allocation and stack slot assignment differ;
// codegen only.
void YunBoCannon::calc_() {
    BigCannon::calc_();

    ksys::act::Actor* actor = getActor();
    ksys::act::ai::ActionBase* current = getCurrentChild();

    if (!mLink.hasProc())
        acquireBroadcastLink();

    if (mFlags.isOn(Flag::FireRequested))
        mFlags.reset(Flag::MatrixSent);

    if (*mCannonSpot_m == 0 && ksys::gdt::getFlag_Fire_Relic_CannonReset_For_Bridge(false)) {
        ksys::gdt::setFlag_Fire_Relic_CannonReset_For_Bridge(false, false);
        if (isCurrentChild("装填口開放") || isCurrentChild("装填完了")) {
            mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
            changeChild("待機");
            return;
        }
    }

    if (isCurrentChild("待機")) {
        if (actor->checkBasicSig()) {
            mFlags.set(Flag::LoadRequested);

            gsys::Model* model = actor->getModel();
            sead::Matrix34f mtx = actor->getMtx();
            if (model && mHoleBoneHandle.isValid()) {
                const gsys::BoneAccessKey& key = mHoleBoneHandle.getKey();
                model->getUnits()[key.model_unit_index]->mModelUnit->getBoneWorldMatrix(
                    &mtx, key.bone_index);
            }
            sendMessageToLinkedActor(mtx, cMsgSendLoadStart, false);
        }
        if (mFlags.isOnAll(Flag::ReadyToLoad)) {
            mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
            changeChild("装填口開放");
            return;
        }
    }

    if (isCurrentChild("装填口開放")) {
        if (actor->checkBasicSig()) {
            if (mFlags.isOn(Flag::HatchOpened)) {
                mFlags.reset(Flag::BallReady);
                changeChild("装填完了");
                return;
            }
        } else {
            sead::Matrix34f mtx = actor->getMtx();
            if (auto* anchor = ksys::act::findLinkReferenceObj(
                    actor, "DestinationAnchor", mReturnAnchorName_s.cstr(), nullptr)) {
                mtx.makeRT(anchor->getRotate(), anchor->getTranslate());
            }
            sendMessageToLinkedActor(mtx, cMsgSendTransform, false);
            if (mFlags.isOn(Flag::LeaveYunbo)) {
                mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
                changeChild("ユン坊離脱");
                return;
            }
        }
    }

    if (isCurrentChild("装填完了")) {
        if (mIsShotReady && mIsBallLoaded && !mFlags.isOn(Flag::MatrixSent)) {
            sead::Matrix34f mtx = actor->getMtx();
            sendMessageToLinkedActor(mtx, cMsgSendFire, false);
            BigCannon::shootCannonBall();
            mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
            mIsShotReady = false;
            mIsBallLoaded = false;
            changeChild("発射");
            return;
        }

        if (!(mFlags.isOn(Flag::HatchOpened) && actor->checkBasicSig())) {
            sead::Matrix34f mtx = actor->getMtx();
            if (auto* anchor = ksys::act::findLinkReferenceObj(
                    actor, "DestinationAnchor", mReturnAnchorName_s.cstr(), nullptr)) {
                mtx.makeRT(anchor->getRotate(), anchor->getTranslate());
            }
            sendMessageToLinkedActor(mtx, cMsgSendTransform, false);
            mFlags.set(Flag::MatrixSent);
            if (mFlags.isOn(Flag::LeaveYunbo)) {
                mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
                changeChild("装填完了後ユン坊離脱");
                return;
            }
        }
    }

    if (isCurrentChild("発射") || isCurrentChild("ユン坊離脱") ||
        isCurrentChild("装填完了後ユン坊離脱")) {
        if (current->isFinished() || current->isFailed()) {
            mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
            changeChild("待機");
        }
    }
}

// NON_MATCHING: the local matrix and the temporary strings are assigned different stack slots and
// scheduled differently; codegen only.
bool YunBoCannon::handleMessage_(const ksys::Message& message) {
    ksys::act::Actor* actor = getActor();

    switch (message.getType().value) {
    case cMsgBallReady:
        if (mFlags.isOn(Flag::LoadRequested))
            mFlags.set(Flag::BallReady);
        else
            mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
        break;
    case cMsgHatchOpened:
        mFlags.set(Flag::HatchOpened);
        break;
    case cMsgLeaveYunbo:
        mFlags.set(Flag::LeaveYunbo);
        break;
    case cMsgFireRequested:
        mFlags.set(Flag::FireRequested);
        break;
    case cMsgReset:
        mFlags.setDirect(mFlags.getDirect() & cLoadStateMask);
        break;
    case cMsgTargetPosition: {
        sead::Matrix34f mtx = actor->getMtx();
        if (auto* anchor = ksys::act::findLinkReferenceObj(actor, "DestinationAnchor",
                                                           mReturnAnchorName_s.cstr(), nullptr)) {
            mtx.makeRT(anchor->getRotate(), anchor->getTranslate());
        }
        sendMessageToLinkedActor(mtx, cMsgSendTargetPosition, true);
        break;
    }
    default:
        break;
    }
    return false;
}

// NON_MATCHING: instruction scheduling and register allocation differ; codegen only.
void YunBoCannon::setLaunchedBallTargetPos(ksys::act::Actor* target, ksys::act::Actor* ball) {
    sead::Vector3f pos = target->getMtx().getTranslation();

    if (auto* anchor = ksys::act::findLinkReferenceObj(getActor(), "DestinationAnchor",
                                                       mReturnAnchorName_s.cstr(), nullptr)) {
        sead::Matrix34f mtx;
        mtx.makeRT(anchor->getRotate(), anchor->getTranslate());
        pos = mtx.getTranslation();
    }

    ball->getRootAi()->getMapUnitParams().setAITreeVariable("TargetPosition",
                                                            ksys::AIDefParamType::Vec3, pos);
}

// NON_MATCHING: the cannon spot value is loaded later than in the original; codegen only.
void YunBoCannon::setLaunchedBallCannonSpot(ksys::act::Actor* ball) {
    const s32 spot = *mCannonSpot_m;
    ball->getRootAi()->getMapUnitParams().setAITreeVariable("CannonSpot", ksys::AIDefParamType::Int,
                                                            spot);
}

void YunBoCannon::leave_() {
    BigCannon::leave_();
}

void YunBoCannon::loadParams_() {
    BigCannon::loadParams_();
    getStaticParam(&mReturnAnchorName_s, "ReturnAnchorName");
    getMapUnitParam(&mCannonSpot_m, "CannonSpot");
    getMapUnitParam(&mActorName_m, "ActorName");
}

}  // namespace uking::ai
