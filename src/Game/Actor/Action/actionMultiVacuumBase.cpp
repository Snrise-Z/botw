#include "Game/Actor/Action/actionMultiVacuumBase.h"

#include <prim/seadFormatPrint.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

MultiVacuumBase::MultiVacuumBase(const InitArg& arg)
    : ksys::act::ai::Action(arg), mPartsVacuumHelper(sead::DynamicCast<uking::act::Enemy>(mActor)) {
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes (the formatter never writes more than 0x20 bytes into
// it), so the stack frame is 0x30 bytes larger, the locals are placed at different offsets and
// one more callee-saved register is used; the parameter names that are built and the calls that
// are made are identical.
MultiVacuumBase::~MultiVacuumBase() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mVacuumNum_s; ++i) {
            {
                sead::StringCutOffPrintFormatter formatter(&name);
                formatter << "Vacuum%d", static_cast<u32>(i);
                formatter.flush();
            }
            ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), name);
        }
    }
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes (the formatter never writes more than 0x20 bytes into
// it), so the stack frame is 0x20 bytes larger and the locals are placed at different offsets;
// the parameter names that are built and the calls that are made are identical.
bool MultiVacuumBase::init_(sead::Heap* heap) {
    mPartsKey.copy("Vacuum0");
    if (!uking::act::setPartsVacuumHelperKey(&mPartsVacuumHelper, heap, mPartsKey))
        return false;
    // 30 triggers: one per frame for a second
    if (!uking::act::initMoveTriggerArray(&mMoveTriggerArray, heap, 30, mActor))
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mVacuumNum_s; ++i) {
            {
                sead::StringCutOffPrintFormatter formatter(&name);
                formatter << "Vacuum%d", static_cast<u32>(i);
                formatter.flush();
            }
            if (!ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap))
                return false;
        }
    }

    return true;
}

// NON_MATCHING: the inline print formatter of this build reserves a 0x40-byte format-mark buffer
// while the original reserves 0x20 bytes (the formatter never writes more than 0x20 bytes into
// it), so the stack frame is 0x20 bytes larger and the locals are placed at different offsets;
// the parameter names that are built and the calls that are made are identical.
void MultiVacuumBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.change(Flag::Changeable, *mChangeableTiming_s == 0);
    mAddedVacuumingTime = false;
    mAddedNearVacuumingTime = false;
    mTime = *mTime_s;
    mMoveTriggerArray.mBaseWeight = *mBaseWeight_s;
    mMoveTriggerArray.mTargetSpeed = *mTargetSpeed_s;
    mMoveTriggerArray.mTargetAccRate = *mTargetAccRate_s;
    // The target link is built in place by constructPartsVacuumHelper.
    auto* target_link =
        reinterpret_cast<ksys::act::BaseProcLink*>(mPartsVacuumHelper.mTargetLinkStorage);
    target_link->reset();
    mPartsVacuumHelper.mState = uking::act::PartsVacuumHelper::State::Idle;
    mNumFoundParts = 0;
    for (; mNumFoundParts < *mVacuumNum_s; ++mNumFoundParts) {
        {
            sead::StringCutOffPrintFormatter formatter(&mPartsKey);
            formatter << "Vacuum%d", static_cast<u32>(mNumFoundParts);
            formatter.flush();
        }
        if (uking::act::isPartsVacuumActorMissing(&mPartsVacuumHelper))
            break;
    }

    mState = State::Start;
    playAS(mStartAS_s.cstr(), false, 0, 0, -1.0f);
}

void MultiVacuumBase::leave_() {
    mPartsKey.copy("Vacuum0");
}

void MultiVacuumBase::loadParams_() {
    getStaticParam(&mTime_s, "Time");
    getStaticParam(&mAddTimeVacuuming_s, "AddTimeVacuuming");
    getStaticParam(&mAddTimeNearVacuuming_s, "AddTimeNearVacuuming");
    getStaticParam(&mVacuumNum_s, "VacuumNum");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mEndDist_s, "EndDist");
    getStaticParam(&mMaxDist_s, "MaxDist");
    getStaticParam(&mTargetAccRate_s, "TargetAccRate");
    getStaticParam(&mTargetSpeed_s, "TargetSpeed");
    getStaticParam(&mBaseWeight_s, "BaseWeight");
    getStaticParam(&mVacuumAngle_s, "VacuumAngle");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mStartAS_s, "StartAS");
    getStaticParam(&mLoopAS_s, "LoopAS");
    getStaticParam(&mEndAS_s, "EndAS");
    getStaticParam(&mVacuumPosOffset_s, "VacuumPosOffset");
}

// NON_MATCHING: pure codegen difference. The set and clear masks of the changeable flag in the
// vacuum state are computed in the opposite order into swapped temporaries; the condition that is
// tested and the flag bits that are written are identical.
void MultiVacuumBase::calc_() {
    switch (mState) {
    case State::Start:
        if (!isFinishedAS(0, 0))
            return;
        playAS(mLoopAS_s.cstr(), false, 0, 0, -1.0f);
        mState = State::Vacuum;
        mTimer.reset(0.0f, 1.0f);
        mFlags.change(Flag::Changeable, *mChangeableTiming_s == 0 || *mChangeableTiming_s == 1);
        break;

    case State::Vacuum:
        calcPartsVacuum(this);
        if (mNumFoundParts >= *mVacuumNum_s ||
            (mTimer.value > static_cast<f32>(mTime) &&
             (uking::act::isPartsVacuumActorMissing(&mPartsVacuumHelper) ||
              uking::act::isPartsVacuumActorSleeping(&mPartsVacuumHelper)))) {
            if (mEndAS_s.isEmpty())
                setFinished();
            else
                playAS(mEndAS_s.cstr(), false, 0, 0, -1.0f);
            mFlags.change(Flag::Changeable, *mChangeableTiming_s == 0);
            mState = State::End;
        } else {
            mTimer.update();
        }
        break;

    case State::End:
        if (isFinishedAS(0, 0))
            setFinished();
        break;
    }
}

bool MultiVacuumBase::handleAck_(const ksys::MessageAck& message) {
    return uking::act::handlePartsVacuumAck(&mPartsVacuumHelper, message);
}

}  // namespace uking::action
