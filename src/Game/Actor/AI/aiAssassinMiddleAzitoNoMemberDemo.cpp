#include "Game/Actor/AI/aiAssassinMiddleAzitoNoMemberDemo.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"

namespace uking::ai {

// NON_MATCHING: the stores for independent member initializers are emitted in a different order.
// Pure instruction scheduling.
AssassinMiddleAzitoNoMemberDemo::AssassinMiddleAzitoNoMemberDemo(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

// NON_MATCHING: the inlined MessageReceiverEnemyNotice destructor recomputes the link addresses
// instead of keeping one in a register. Pure register allocation.
AssassinMiddleAzitoNoMemberDemo::~AssassinMiddleAzitoNoMemberDemo() = default;

bool AssassinMiddleAzitoNoMemberDemo::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of dispatching
// through the receiver's vtable; the remaining differences are register allocation. Codegen only.
void AssassinMiddleAzitoNoMemberDemo::enter_(ksys::act::ai::InlineParamPack* params) {
    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    mReceiver.resetPayload();

    mDelayTimeMin = sead::Mathi::min(*mDelayTimeMin_s, *mDelayTimeMax_s);
    mDelayTimeMax = sead::Mathi::max(*mDelayTimeMin_s, *mDelayTimeMax_s);

    s32 delay = mDelayTimeMin;
    if (mDelayTimeMax - mDelayTimeMin != 0)
        delay += sead::GlobalRandom::instance()->getU32(mDelayTimeMax - mDelayTimeMin);
    mTimer = static_cast<f32>(delay);

    mIsWaiting = false;
    changeChild("待機");
}

// NON_MATCHING: the child's vtable pointer is kept across branches in the original but reloaded
// here, and values are assigned to different registers. Pure register allocation / scheduling.
void AssassinMiddleAzitoNoMemberDemo::calc_() {
    if (mIsWaiting) {
        ksys::Timer::update(&mTimer, -1.0f);
    } else if (mReceiver.mReceived) {
        mIsWaiting = true;
    }

    if (isCurrentChild("気づき")) {
        if (mNoticeTime < 0.0f)
            getActor()->requestNoticeUIState(0, 0.0f);
        else
            mNoticeTime = -1.0f;
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (child->isFinished())
            setFinished();
        else
            setFailed();
    } else if (child->isChangeable() && isCurrentChild("待機") && mTimer < 0.0f) {
        changeToNoticeChild();
    }
}

// NON_MATCHING: clang devirtualises the resetPayload call to a direct call instead of dispatching
// through the receiver's vtable; the remaining differences are register allocation. Codegen only.
void AssassinMiddleAzitoNoMemberDemo::changeToNoticeChild() {
    getActor()->requestNoticeUIState(4, 0.0f);
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::IsAlert);
    mNoticeTime = 20.0f;

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(&mReceiver.mTargetLink, &access);
    setEnemyTarget(getActor(), &mReceiver.mTargetLink, &access.getActorMtx(), nullptr);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mReceiver.mTargetPos, "TargetPos", -1);
    changeChild("気づき", &pack);

    mReceiver.mReceived = false;
    mReceiver.mLink.reset();
    mReceiver.resetPayload();
}

void AssassinMiddleAzitoNoMemberDemo::leave_() {
    getActor()->requestNoticeUIState(0, 0.0f);
}

void AssassinMiddleAzitoNoMemberDemo::loadParams_() {
    getStaticParam(&mDelayTimeMin_s, "DelayTimeMin");
    getStaticParam(&mDelayTimeMax_s, "DelayTimeMax");
}

// NON_MATCHING: the result of receive() is zero-extended at the join point of the two returns
// instead of right after the call. Pure instruction scheduling.
bool AssassinMiddleAzitoNoMemberDemo::handleMessage_(const ksys::Message& message) {
    if (isCurrentChild("待機") && !mReceiver.mReceived)
        return mReceiver.receive(message) & 1;

    return false;
}

}  // namespace uking::ai
