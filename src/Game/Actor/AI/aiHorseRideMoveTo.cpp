#include "Game/Actor/AI/aiHorseRideMoveTo.h"

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// Message types used by the horse ride command. TODO: name them once the sender is decompiled.
static constexpr u32 cFinishMessageType = 0x02380000;
static constexpr u32 cFailMessageType = 0x02380001;

HorseRideMoveTo::HorseRideMoveTo(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRideMoveTo::~HorseRideMoveTo() = default;

bool HorseRideMoveTo::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: clang devirtualises the resetPayload calls to direct calls instead of dispatching
// through the receivers' vtable.
void HorseRideMoveTo::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("指令", &pack);

    mFinishReceiver.reset();
    mFinishReceiver.resetPayload();
    mFailReceiver.reset();
    mFailReceiver.resetPayload();
}

void HorseRideMoveTo::calc_() {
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
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        const f32 radius = *mFinRadius_s + act::getWeaponAttackRange(getActor(), *mWeaponIdx_s);
        const f32 dx = actor_pos.x - mTargetPos_d->x;
        const f32 dz = actor_pos.z - mTargetPos_d->z;
        if (dx * dx + dz * dz <= radius * radius || mFinishReceiver.mReceived)
            setFinished();
        else if (mFailReceiver.mReceived)
            setFailed();
    }

    child->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

void HorseRideMoveTo::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRideMoveTo::loadParams_() {
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mFinRadius_s, "FinRadius");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: clang merges the copy of the message source into a shared tail block instead of
// open-coding it in each branch.
bool HorseRideMoveTo::handleMessage_(const ksys::Message& message) {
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
