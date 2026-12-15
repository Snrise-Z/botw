#include "Game/Actor/Action/actionBasicSignalEnemyForceNotice.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

BasicSignalEnemyForceNotice::BasicSignalEnemyForceNotice(const InitArg& arg)
    : BasicSignalEnemyNotice(arg), mSender(*getActor()) {}

// NON_MATCHING: the compiler recomputes the second payload-link address before resetting it
// instead of keeping it in a callee-saved register; the vtable stores and link resets are
// identical. Codegen only.
BasicSignalEnemyForceNotice::~BasicSignalEnemyForceNotice() = default;

bool BasicSignalEnemyForceNotice::init_(sead::Heap* heap) {
    return BasicSignalEnemyNotice::init_(heap);
}

void BasicSignalEnemyForceNotice::enter_(ksys::act::ai::InlineParamPack* params) {
    BasicSignalEnemyNotice::enter_(params);
    mTimer = 0.0f;
}

void BasicSignalEnemyForceNotice::leave_() {
    BasicSignalEnemyNotice::leave_();
}

void BasicSignalEnemyForceNotice::loadParams_() {
    BasicSignalEnemyNotice::loadParams_();
    getStaticParam(&mInterval_s, "Interval");
}

void BasicSignalEnemyForceNotice::calc_() {
    BasicSignalEnemyNotice::calc_();
}

void BasicSignalEnemyForceNotice::onBasicSigOn() {
    forceNoticePlayerToLinkedActors();
    mTimer = static_cast<f32>(*mInterval_s);
}

void BasicSignalEnemyForceNotice::calcBasicSigOn() {
    if (mTimer <= 0.0f) {
        forceNoticePlayerToLinkedActors();
        mTimer = static_cast<f32>(*mInterval_s);
    } else {
        ksys::Timer::update(&mTimer, -1.0f);
    }
}

void BasicSignalEnemyForceNotice::forceNoticePlayerToLinkedActors() {
    ksys::act::BaseProcLink& player_link = uking::act::PlayerInfo::getSomeProcLink();
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&player_link, &accessor);

    const sead::Matrix34f& mtx = accessor.getActorMtx();
    const f32 x = mtx.m[0][3];
    const f32 y = mtx.m[1][3];
    const f32 z = mtx.m[2][3];

    ksys::act::Actor* actor = mActor;
    mSender.mLock.lock();
    mSender.mTargetLink = player_link;
    mSender.mSenderLink.acquire(actor, false);
    mSender.mNoticeType = 0;
    mSender.mPriority = 2;
    mSender.mPos.set(x, y, z);
    mSender.mIsForce = 2;
    mSender.mLock.unlock();

    uking::ai::sendMessageToLinkedActorsByName(mActor, &mSender, nullptr);
}

}  // namespace uking::action
