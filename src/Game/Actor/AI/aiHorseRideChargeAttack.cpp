#include "Game/Actor/AI/aiHorseRideChargeAttack.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/System/actActorAtk.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Camera/CameraMgr.h"
#include "KingSystem/Utils/MathUtil.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// TODO: give the message type a proper name once the sender is decompiled.
static constexpr u32 cChargeFailMessageType = 0x03800022;

HorseRideChargeAttack::HorseRideChargeAttack(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

HorseRideChargeAttack::~HorseRideChargeAttack() = default;

bool HorseRideChargeAttack::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: clang stores the two identical timer values with a paired 32-bit store instead of
// a single wider store; the stored values are identical.
void HorseRideChargeAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer.reset(8.0);
    mHasAttackInfo = false;
    changeToCommandChild();
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of dispatching
// through the receiver's vtable.
void HorseRideChargeAttack::changeToCommandChild() {
    mReceiver.reset();
    mReceiver.resetPayload();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("指令", &pack);
}

// NON_MATCHING: pure codegen difference. The compiler keeps the actor position in floating-point
// registers across the gravity lookup, assigns the direction and gravity vectors to different stack
// slots, uses the equivalent unordered comparison for the facing check and materialises the attack
// information boolean differently; the computed values are identical.
void HorseRideChargeAttack::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("指令")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("待機", &pack);
        } else if (child->isFailed()) {
            setFailed();
        } else {
            setFinished();
        }
    } else if (child->isChangeable()) {
        if (mHasAttackInfo)
            setFinished();
        if (mReceiver.mReceived)
            setFinished();
        if (mTimer.value <= sead::Mathf::epsilon())
            setFinished();

        if (!isCurrentChild("指令")) {
            sead::Vector3f up_dir;
            sead::Vector3f dir = *mTargetPos_d - mActor->getMtx().getTranslation();

            uking::act::getActorGravity(&up_dir, mActor);
            up_dir = -up_dir;
            if (up_dir.normalize() < sead::Mathf::epsilon())
                up_dir = sead::Vector3f::ey;

            ksys::util::projectOnPlane(&dir, dir, up_dir);
            dir.normalize();

            sead::Vector3f front_dir = mActor->getMtx().getBase(2);
            ksys::util::projectOnPlane(&front_dir, front_dir, up_dir);
            front_dir.normalize();

            if (front_dir.dot(dir) < sead::Mathf::cos(*mAttackableAngle_s))
                setFinished();
        }
    }

    if (!mHasAttackInfo) {
        bool has_attack_info =
            equippedWeaponHasAttackInfo(mActor, *mWeaponIdx_s) || uking::act::hasAttackInfo(mActor);
        if (!has_attack_info) {
            if (auto* horse = getRideHorseActor(mActor))
                has_attack_info = uking::act::hasAttackInfo(horse);
        }
        mHasAttackInfo = has_attack_info;
    }

    if (cam::isVisibleFromCamera(mActor->getCenterPos(), mActor->getScale().x * 0.8f))
        mTimer.reset(8.0);
    else
        mTimer.update();

    child->setDynamicParam(*mTargetPos_d, "TargetPos");
}

void HorseRideChargeAttack::leave_() {
    ksys::act::ai::Ai::leave_();
}

void HorseRideChargeAttack::loadParams_() {
    getStaticParam(&mUpperBodyASSlot_s, "UpperBodyASSlot");
    getStaticParam(&mLowerBodyASSlot_s, "LowerBodyASSlot");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mAttackableAngle_s, "AttackableAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool HorseRideChargeAttack::handleMessage_(const ksys::Message& message) {
    if (message.getType().value == cChargeFailMessageType) {
        mReceiver.mReceived = true;
        mReceiver.mSource = message.getSource();
        return true;
    }

    return false;
}

}  // namespace uking::ai
