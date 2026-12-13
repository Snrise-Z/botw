#include "Game/Actor/AI/aiStoneOctarockWait.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/Damage/actDamageManagerBase.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSensor.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSourcePool.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/aiRootAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// NON_MATCHING: the order of the member initialisation stores differs; the stored values are
// identical.
StoneOctarockWait::StoneOctarockWait(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the original inlines the base DamageCallback destructor into this destructor;
// this build unregisters the callback here and then still calls the base destructor, whose
// removal check is a no-op because the callback was already unregistered. Behaviour is identical.
StoneOctarockWait::~StoneOctarockWait() {
    if (mDamageCallback.mDamageManager)
        mDamageCallback.mDamageManager->removeDamageCallback(&mDamageCallback);
}

bool StoneOctarockWait::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void StoneOctarockWait::addNoDamageCallback() {
    auto* damage_mgr = mActor->getDamageMgr();
    if (!mDamageCallback.mDamageManager)
        damage_mgr->addDamageCallback(4, &mDamageCallback);
}

void StoneOctarockWait::removeNoDamageCallback() {
    mActor->getDamageMgr()->removeDamageCallback(&mDamageCallback);
}

bool StoneOctarockWait::isTerrorOverNoticeLevel() const {
    auto* awareness = mActor->getAwareness();
    if (!awareness || !awareness->mSenseSensor)
        return false;

    // AwarenessSenseSensor is only modelled as a standalone interface, but the actual sensor
    // derives from AwarenessSensor, which owns the source pool we need here.
    auto* sensor = reinterpret_cast<ksys::act::AwarenessSensor*>(awareness->mSenseSensor);
    auto& pool = sensor->getSourcePool();
    if (pool.getNumSources() < 1)
        return false;

    auto* source = pool.getSource(0);
    if (!source)
        return false;

    return source->getTerrorLevel() >= static_cast<f32>(*mNoticeTerrorLevel_s);
}

void StoneOctarockWait::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 guard_end_time = *mGuardEndTime_s;
    mGuardEndTimerMin = guard_end_time;
    mGuardEndTimerMax = guard_end_time;
    mGuardEndTimer = static_cast<f32>(guard_end_time);

    if (mActor->getRootAi()->_16e.isOnBit(int(ksys::act::ai::RootAiFlag2::_1))) {
        addNoDamageCallback();
        changeChild("ガード待機", params);
    } else if (isTerrorOverNoticeLevel()) {
        addNoDamageCallback();
        changeChild("高速ガード開始", params);
    } else {
        changeChild("通常", params);
    }
}

void StoneOctarockWait::leave_() {
    removeNoDamageCallback();
}

void StoneOctarockWait::loadParams_() {
    getStaticParam(&mGuardEndTime_s, "GuardEndTime");
    getStaticParam(&mNoticeTerrorLevel_s, "NoticeTerrorLevel");
}

bool StoneOctarockWait::handleMessage_(const ksys::Message& message) {
    // 0x3000003: forces the octarock back into a guard state.
    if (message.getType().value != 0x3000003)
        return false;

    if (isCurrentChild("ガード開始") || isCurrentChild("高速ガード開始"))
        mDamageCallback.mEnabled = false;

    return false;
}

bool StoneOctarockWait::isChangeable() const {
    auto* child = getCurrentChild();
    if (!child->isChangeable())
        return false;

    return isCurrentChild("通常");
}

// NON_MATCHING: register allocation differs, and the negation of the guard-start condition is
// computed per branch instead of once after the branches join; the computed values are identical.
void StoneOctarockWait::calc_() {
    if (isCurrentChild("ガード開始") || isCurrentChild("高速ガード開始")) {
        bool blocked = uking::act::isSlowTimeMaybe();
        if (!blocked)
            blocked = mActor->getConnectedCalcChild() == nullptr;
        mDamageCallback.mEnabled = !blocked;
    } else {
        mDamageCallback.mEnabled = true;
    }

    f32& guard_end_timer = mGuardEndTimer;
    if (isTerrorOverNoticeLevel()) {
        s32 value = mGuardEndTimerMin;
        if (mGuardEndTimerMax != mGuardEndTimerMin)
            value = sead::GlobalRandom::instance()->getU32(mGuardEndTimerMax - mGuardEndTimerMin) +
                    value;
        guard_end_timer = static_cast<f32>(value);
    } else {
        ksys::Timer::update(&guard_end_timer, -1.0f);
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("高速ガード開始")) {
            addNoDamageCallback();
            changeChild("ガード待機");
        } else if (isCurrentChild("ガード待機")) {
            removeNoDamageCallback();
            changeChild("ガード終了");
        } else if (isCurrentChild("ガード終了")) {
            changeChild("通常");
        } else if (child->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    } else if (child->isChangeable()) {
        if (isCurrentChild("通常") || isCurrentChild("ガード終了")) {
            if (isTerrorOverNoticeLevel()) {
                addNoDamageCallback();
                changeChild("高速ガード開始");
            }
        } else if (isCurrentChild("ガード待機")) {
            if (guard_end_timer <= 0.0f) {
                removeNoDamageCallback();
                changeChild("ガード終了");
            }
        }
    }
}

}  // namespace uking::ai
