#include "Game/Actor/AI/aiAssassinBossRootBase.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/ActorSystem/actBaseProc.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::ai {

namespace {

/// Clears the payload that a message receiver copied into itself.
void resetMessageReceiver(uking::act::MessageReceiverLink& receiver) {
    receiver.mReceived = false;
    receiver.mLink.reset();
    receiver.resetPayload();
}

}  // namespace

AssassinBossRootBase::AssassinBossRootBase(const InitArg& arg) : EnemyRoot(arg) {}

AssassinBossRootBase::~AssassinBossRootBase() = default;

bool AssassinBossRootBase::init_(sead::Heap* heap) {
    return EnemyRoot::init_(heap);
}

void AssassinBossRootBase::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyRoot::enter_(params);

    if (isRootAiParamINot5()) {
        resetMessageReceiver(mBossSleep);
        resetMessageReceiver(mBossAwake);
    }

    mActor->getActorFlags2().set(ksys::act::Actor::ActorFlag2::IsAware);

    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    act::PlayerBase::runeMgrCheckCanUseSquareBomb(accessor);
    setEnemyTarget(mActor, &act::PlayerInfo::getSomeProcLink(), &accessor.getActorMtx(),
                   ksys::act::acc::getPosition2(accessor));

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mField_e90 = 4;

    resetMessageReceiver(mBossSleep);
    resetMessageReceiver(mBossAwake);

    mTimer = 10.0f;

    if (!mDamageCallbackB.mDamageManager) {
        mDamageCallbackB.mRockBallDamage = *mRockBallDamage_s;
        addDamageCallback(mActor, 2, &mDamageCallbackB);
    }

    if (auto* cc = mActor->getCharacterController())
        cc->mFlags2.set(0xc00);
}

void AssassinBossRootBase::calc_() {
    syncIsInHyruleCastleAreaToAwarenessMaybe(this);

    if (isCurrentChild("撤退")) {
        auto* child = getCurrentChild();
        if (!child->isFinished() && !child->isFailed())
            return;

        if (mBossAwake.mReceived) {
            changeToCalled();
            resetMessageReceiver(mBossSleep);
            mTimer = 10.0f;
        } else {
            ksys::xlink::xlinkSearchAndEmit(mActor, "Doron", ksys::xlink::SearchType::Both,
                                            nullptr);
            mActor->sleep(ksys::act::BaseProc::SleepWakeReason::Normal);
        }
        resetMessageReceiver(mBossAwake);
        return;
    }

    if (mBossAwake.mReceived) {
        resetMessageReceiver(mBossSleep);
        resetMessageReceiver(mBossAwake);
    }

    if (mBossSleep.mReceived)
        ksys::Timer::update(&mTimer, -1.0f);
    else
        mTimer = 10.0f;

    if (isCurrentChild("強制ワープ回避")) {
        ksys::act::ActorLinkConstDataAccess accessor;
        act::PlayerInfo::getPlayerMaybe(&accessor);
        sead::Vector3f pos;
        accessor.getActorMtx().getTranslation(pos);
        getCurrentChild()->setDynamicParam(pos, "TargetPos");

        if (mShouldChangeToAbyss) {
            changeToAbyss();
        } else {
            auto* child = getCurrentChild();
            if (child->isFinished() || child->isFailed())
                changeChild("通常", nullptr);
            else
                EnemyRoot::calc_();
        }
        return;
    }

    if (isCurrentChild("リアクション")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed())
            changeChild("リアクション復帰", nullptr);
        else
            EnemyRoot::calc_();
        return;
    }

    if (isCurrentChild("リアクション復帰")) {
        auto* child = getCurrentChild();
        if (child->isFinished() || child->isFailed()) {
            changeToNormal();
            return;
        }
        if (mTimer <= 0.0f) {
            changeChild("撤退", nullptr);
            resetMessageReceiver(mBossSleep);
            return;
        }
        if (shouldForceWarpAvoid())
            changeToForceWarpAvoid();
        return;
    }

    auto* child = getCurrentChild();
    if (child->isChangeable() && mTimer <= 0.0f) {
        changeChild("撤退", nullptr);
        resetMessageReceiver(mBossSleep);
        return;
    }
    if (shouldForceWarpAvoid())
        changeToForceWarpAvoid();
    else
        EnemyRoot::calc_();
}

void AssassinBossRootBase::leave_() {
    EnemyRoot::leave_();

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor))
        enemy->mField_e90 = 1;

    removeDamageCallbackTiming(mActor, &mDamageCallbackA);

    if (auto* cc = mActor->getCharacterController()) {
        act::dampCharacterControllerLinearVelocity(cc, 0.0f);
        act::dampCharacterControllerAngularVelocity(cc, 0.0f);
    } else if (auto* body = mActor->getMainBody()) {
        act::dampRigidBodyLinearVelocity(body, 0.0f);
        act::dampRigidBodyAngularVelocity(body, 0.0f);
    }

    if (mDamageCallbackB.mDamageManager)
        removeDamageCallbackTiming(mActor, &mDamageCallbackB);
}

// NON_MATCHING: the register allocator assigns the message pointer a different callee-saved
// register and materialises the address of mSource instead of using an offset; the message
// handling itself is identical.
bool AssassinBossRootBase::handleMessage_(const ksys::Message& message) {
    if (EnemyRoot::handleMessage_(message))
        return true;

    if (message.getType().value == 0x0800007d) {
        mBossSleep.mReceived = true;
        mBossSleep.mSource = message.getSource();
        return true;
    }
    if (message.getType().value == 0x0800007e) {
        mBossAwake.mReceived = true;
        mBossAwake.mSource = message.getSource();
        return true;
    }
    return false;
}

// NON_MATCHING: the register allocator keeps the SafeString vtable in a different register and
// computes the address of mRockBallDamage_s before the first getStaticParam call; the calls and
// their order are identical.
void AssassinBossRootBase::loadParams_() {
    EnemyRoot::loadParams_();
    getStaticParam(&mChangeModeLifeRatio_s, "ChangeModeLifeRatio");
    getStaticParam(&mRockBallDamage_s, "RockBallDamage");
}

void AssassinBossRootBase::changeToCalled() {
    changeChild("呼ばれ", nullptr);
}

bool AssassinBossRootBase::shouldForceWarpAvoid() {
    return false;
}

void AssassinBossRootBase::changeToForceWarpAvoid() {
    ksys::act::ActorLinkConstDataAccess accessor;
    act::PlayerInfo::getPlayerMaybe(&accessor);
    sead::Vector3f pos;
    accessor.getActorMtx().getTranslation(pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("強制ワープ回避", &pack);
}

void AssassinBossRootBase::removeDamageCallback() {
    removeDamageCallbackTiming(mActor, &mDamageCallbackA);
}

void AssassinBossRootBase::registerChangeModeHpCallback(s32 hp) {
    mDamageCallbackA.mChangeModeHp = hp;
    addDamageCallback(mActor, 4, &mDamageCallbackA);
}

}  // namespace uking::ai
