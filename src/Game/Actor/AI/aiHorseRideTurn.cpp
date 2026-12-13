#include "Game/Actor/AI/aiHorseRideTurn.h"

#include <math/seadMathCalcCommon.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// TODO: give the message types proper names once the sender is decompiled.
static constexpr u32 cFinishMessageType = 0x03800025;
static constexpr u32 cFailMessageType = 0x03800026;

HorseRideTurn::HorseRideTurn(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRideTurn::~HorseRideTurn() = default;

bool HorseRideTurn::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: clang devirtualises the resetPayload calls to direct calls instead of dispatching
// through the receivers' vtable.
void HorseRideTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    mFailReceiver.reset();
    mFailReceiver.resetPayload();
    mFinishReceiver.reset();
    mFinishReceiver.resetPayload();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("指令", &pack);
}

// NON_MATCHING: clang allocates the temporaries for the two normalised directions to different
// registers and orders the loads differently; the computed values are identical.
void HorseRideTurn::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("指令")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("待機", &pack);
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable()) {
        sead::Vector3f forward = getActor()->getMtx().getBase(2);
        forward.normalize();
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        sead::Vector3f dir = *mTargetPos_d - actor_pos;
        dir.normalize();
        if (forward.dot(dir) >= sead::Mathf::cos(*mFinAngle_s) || mFinishReceiver.mReceived)
            setFinished();
        else if (mFailReceiver.mReceived)
            setFailed();
    }

    child->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

void HorseRideTurn::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRideTurn::loadParams_() {
    getStaticParam(&mFinAngle_s, "FinAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: clang merges the copy of the message source into a shared tail block instead of
// open-coding it in each branch.
bool HorseRideTurn::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cFinishMessageType) {
        mFinishReceiver.mReceived = true;
        mFinishReceiver.mSource = message.getSource();
        return true;
    }

    if (message.getType().value == cFailMessageType) {
        mFailReceiver.mReceived = true;
        mFailReceiver.mSource = message.getSource();
        return true;
    }

    return false;
}

}  // namespace uking::ai
