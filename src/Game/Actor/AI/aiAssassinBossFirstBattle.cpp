#include "Game/Actor/AI/aiAssassinBossFirstBattle.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

AssassinBossFirstBattle::AssassinBossFirstBattle(const InitArg& arg) : EnemyBattle(arg) {}

AssassinBossFirstBattle::~AssassinBossFirstBattle() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            name.format("%s%d", mIronBallKeyName_s.cstr(), i);
            ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), name);
        }
    }

    mSenders.freeBuffer();
}

// NON_MATCHING: pure codegen difference; in the loop that assigns the senders' transceivers the
// compiler schedules the actor pointer load and the loop counter increment differently. The
// stored values and the loop bounds are identical.
bool AssassinBossFirstBattle::init_(sead::Heap* heap) {
    mSenders.tryAllocBuffer(*mIronBallNum_s, heap);
    if (!mSenders.getBufferPtr())
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            name.format("%s%d", mIronBallKeyName_s.cstr(), i);
            ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap);
        }
    }

    for (s32 i = 0; i < *mIronBallNum_s; ++i)
        mSenders[i].mTransceiver = &mActor->getMessageTransceiver();

    return true;
}

void AssassinBossFirstBattle::enter_(ksys::act::ai::InlineParamPack* params) {
    EnemyBattle::enter_(params);
    mWaitFrameMin = 10;
    mWaitFrameMax = 15;
}

void AssassinBossFirstBattle::leave_() {
    EnemyBattle::leave_();
    // 6: asks the iron balls to lose consciousness.
    notifyPartsActorsState(6, 0);
}

void AssassinBossFirstBattle::loadParams_() {
    EnemyBattle::loadParams_();
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mIronBallKeyName_s, "IronBallKeyName");
    getStaticParam(&mGuardAngle_s, "GuardAngle");
    getStaticParam(&mAttackInterseptDist_s, "AttackInterseptDist");
}

// NON_MATCHING: pure codegen difference; the compiler materialises the zero term of the XZ
// distance one instruction later than the original and keeps one of the target's components in a
// different temporary float register. All computed values and calls are identical.
void AssassinBossFirstBattle::calc_() {
    if (getCurrentChild()->isChangeable() && isCurrentChild("戦闘攻撃")) {
        if (calcTargetDistXZ() <= *mAttackInterseptDist_s) {
            // 5: asks the iron balls to drop down on the target.
            notifyPartsActorsState(5, 45);
            changeToBattlePrepare();
            return;
        }
    }

    EnemyBattle::calc_();
}

void AssassinBossFirstBattle::notifyPartsActorsState(s32 command, s32 wait_time) {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            name.format("%s%d", mIronBallKeyName_s.cstr(), i);
            auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);

            auto& sender = mSenders[i];
            auto* actor = mActor;
            const sead::Vector3f pos = actor->getMtx().getTranslation();
            sender.mPayload.mLock.lock();
            sender.mPayload.mLink.acquire(actor, false);
            sender.mPayload.mOwnerLink = enemy->getTargetInfo().mTargetLink;
            sender.mPayload.mWaitTime = wait_time;
            sender.mPayload.mBallPos = pos;
            sender.mPayload.mAngle = sead::Vector3f::zero;
            sender.mPayload.mCenterPos = pos;
            sender.mPayload.mCommand = command;
            sender.mPayload.mLevel = 0;
            sender.mPayload.mLock.unlock();
            mSenders[i].sendMessageToProcLink(&link, true);
        }
    }
}

// NON_MATCHING: pure codegen difference; the compiler materialises the zero term of the XZ
// distance one instruction later than the original and keeps one of the target's components in a
// different temporary float register. All computed values and calls are identical.
bool AssassinBossFirstBattle::isTargetInAttackAngle() {
    // A target that is closer than the intercept distance is out of the throw's reach.
    if (calcTargetDistXZ() <= *mAttackInterseptDist_s)
        return false;

    return EnemyBattle::isTargetInAttackAngle();
}

inline f32 AssassinBossFirstBattle::calcTargetDistXZ() const {
    auto* actor = mActor;
    const sead::Vector3f* target_pos = getEnemyTargetPos(actor);
    const sead::Vector3f& pos = actor->getMtx().getTranslation();
    const sead::Vector3f diff(target_pos->x - pos.x, 0.0f, target_pos->z - pos.z);
    return diff.length();
}

bool AssassinBossFirstBattle::isReadyToAttack() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            name.format("%s%d", mIronBallKeyName_s.cstr(), i);
            auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);

            if (!link.hasProc() || link.hasProcInCalcState())
                return false;
        }
    }

    return true;
}

}  // namespace uking::ai
