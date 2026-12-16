#include "Game/Actor/Horse/AI/aiHorseRiddenByEnemyAI.h"

#include "Game/Actor/actRideable.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actIDamageManager.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

namespace {

// Message types sent by the rider's action.
constexpr u32 cMoveToMessage = 0x03800003;
constexpr u32 cTurnMessage = 0x03800005;
constexpr u32 cChargeMessage = 0x03800006;
constexpr u32 cStopMessage = 0x03800007;
constexpr u32 cChaseMessage = 0x03800008;
constexpr u32 cNormalMessage = 0x0380000a;

// Reply message types sent back to the rider.
constexpr u32 cChaseFailedMessage = 0x03800021;
constexpr u32 cChargeFailedMessage = 0x03800022;
constexpr u32 cMoveToFinishedMessage = 0x03800023;
constexpr u32 cMoveToFailedMessage = 0x03800024;
constexpr u32 cTurnFinishedMessage = 0x03800025;
constexpr u32 cTurnFailedMessage = 0x03800026;

}  // namespace

HorseRiddenByEnemyAI::HorseRiddenByEnemyAI(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRiddenByEnemyAI::~HorseRiddenByEnemyAI() = default;

bool HorseRiddenByEnemyAI::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void HorseRiddenByEnemyAI::enter_(ksys::act::ai::InlineParamPack* params) {
    mTargetActorLink.reset();
    mAngryTimer = 0.0f;
    mRetryTimer = -1.0f;
    _78 = false;
    changeChild("通常");
}

void HorseRiddenByEnemyAI::leave_() {
    if (auto* rideable = mActor->getRideable())
        rideable->setRideState(0);
}

// NON_MATCHING: the original reads the rideable's flag word with a full-width load and this build
// narrows it to a byte load; the vector copy and float comparisons are also scheduled differently
// (one comparison is recomputed and a different predicate is used for "less than zero"). The
// executed logic and the values computed are identical.
void HorseRiddenByEnemyAI::calc_() {
    auto* child = getCurrentChild();
    if (!child)
        return;

    const sead::SafeString name(child->getName());

    if (auto* rideable = mActor->getRideable()) {
        auto* as = mActor->getASList();
        f32 value;
        if (rideable->mFlags & 1) {
            const f32 a =
                as->getSequenceValue(0, rideable->getGearSlotMaybe(), ksys::as::getSlotFrame, 0);
            const f32 b = as->getSequenceValue(0, rideable->getGearSlotMaybe(),
                                               ksys::as::getSlotFrameRate, 0);
            mAngryTimer = a * b * *mAngryASPeriods_s;
            if (mAngryTimer > 0.0f) {
                ksys::Timer::update(&mAngryTimer, -1.0f);
                value = 1.0f;
            } else {
                value = 0.0f;
            }
        } else {
            if (mAngryTimer > 0.0f) {
                ksys::Timer::update(&mAngryTimer, -1.0f);
                value = 1.0f;
            } else {
                value = 0.0f;
            }
        }
        as->setObjectStateValue(0xe, 0, value);
    }

    if (static_cast<s32>(mActor->getDamageMgr()->getDamage()) > 0) {
        if (name == "落馬させる")
            return;
        changeChild("落馬させる");
        return;
    }

    if (name == "落馬させる") {
        if (child->isFinished() || child->isFailed())
            setFailed();
        return;
    }

    if (name == "突進") {
        ksys::act::ActorLinkConstDataAccess accessor;
        if (ksys::act::acquireActor(&mTargetActorLink, &accessor)) {
            const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
            child->setDynamicParam(pos, "TargetPos");
        }
    }

    if (child->isFinished()) {
        if (name == "指定位置に移動") {
            sendMessageMaybe(mMsgSource, ksys::MessageType(cMoveToFinishedMessage), nullptr);
            changeChild("待機");
            mRetryTimer = -1.0f;
        } else if (name == "指定方向を向く") {
            sendMessageMaybe(mMsgSource, ksys::MessageType(cTurnFinishedMessage), nullptr);
            changeChild("待機");
            mRetryTimer = -1.0f;
        } else {
            changeChild(mChildIdx);
        }
        return;
    }

    if (child->isFailed()) {
        if (name == "指定位置に移動") {
            sendMessageMaybe(mMsgSource, ksys::MessageType(cMoveToFailedMessage), nullptr);
        } else if (name == "指定方向を向く") {
            sendMessageMaybe(mMsgSource, ksys::MessageType(cTurnFailedMessage), nullptr);
        } else if (name == "追跡・並走") {
            sendMessageMaybe(mMsgSource, ksys::MessageType(cChaseFailedMessage), nullptr);
        } else if (name == "突進") {
            sendMessageMaybe(mMsgSource, ksys::MessageType(cChargeFailedMessage), nullptr);
            mTargetActorLink.reset();
        } else if (name == "通常") {
            changeChild("待機");
            mRetryTimer = 0.0f;
            return;
        }
        changeChild("通常");
        return;
    }

    if (child->isChangeable()) {
        if (name != "待機")
            return;
        if (mRetryTimer < 0.0f)
            return;
        ksys::Timer::update(&mRetryTimer, 1.0f);
        if (mRetryTimer < *mFramesRetryNormalActionAtFailed_s)
            return;
        changeChild("通常");
    }
}

// NON_MATCHING: the original merges the identical unlock epilogue of the four locking cases into
// a single block at the end of the function, while this build emits the unlock once per case;
// register allocation and instruction scheduling also differ. The executed logic is identical.
bool HorseRiddenByEnemyAI::handleMessage_(const ksys::Message& message) {
    const bool changeable = getCurrentChild()->isChangeable();

    switch (message.getType().value) {
    case cMoveToMessage: {
        if (!changeable)
            break;

        auto* data = static_cast<TargetPosMessage*>(message.getUserData());
        data->lock.lock();
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(data->target, "TargetPos", -1);
        changeChild("指定位置に移動", &pack);
        mMsgSource = message.getSource();
        data->lock.unlock();
        break;
    }
    case cTurnMessage: {
        if (!changeable)
            break;

        auto* data = static_cast<TargetPosMessage*>(message.getUserData());
        data->lock.lock();
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(data->target, "TargetDirection", -1);
        changeChild("指定方向を向く", &pack);
        mMsgSource = message.getSource();
        data->lock.unlock();
        break;
    }
    case cChargeMessage: {
        if (!changeable)
            break;

        auto* data = static_cast<TargetActorMessage*>(message.getUserData());
        data->lock.lock();
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&data->target, &accessor);
        const sead::Vector3f pos = accessor.getActorMtx().getTranslation();
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(pos, "TargetPos", -1);
        pack.addActor(data->target, "TargetActor", -1);
        pack.addFloat(0.0f, "DistanceKept", -1);
        changeChild("突進", &pack);
        mMsgSource = message.getSource();
        mTargetActorLink = data->target;
        data->lock.unlock();
        break;
    }
    case cStopMessage:
        if (changeable && !isCurrentChild("待機")) {
            changeChild("待機");
            mRetryTimer = -1.0f;
        }
        break;
    case cChaseMessage: {
        if (!changeable)
            break;

        auto* data = static_cast<TargetActorMessage*>(message.getUserData());
        data->lock.lock();
        ksys::act::ai::InlineParamPack pack;
        pack.addActor(data->target, "TargetActor", -1);
        pack.addFloat(data->distance, "DistanceKept", -1);
        changeChild("追跡・並走", &pack);
        mMsgSource = message.getSource();
        data->lock.unlock();
        break;
    }
    case cNormalMessage:
        if (changeable && !isCurrentChild("通常"))
            changeChild("通常");
        break;
    default:
        return false;
    }

    return true;
}

void HorseRiddenByEnemyAI::loadParams_() {
    getStaticParam(&mAngryASPeriods_s, "AngryASPeriods");
    getStaticParam(&mFramesRetryNormalActionAtFailed_s, "FramesRetryNormalActionAtFailed");
}

}  // namespace uking::ai
