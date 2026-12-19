#include "Game/Actor/Action/actionAssassinBossIronBallAttack.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

AssassinBossIronBallAttack::AssassinBossIronBallAttack(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

AssassinBossIronBallAttack::~AssassinBossIronBallAttack() {
    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            name.format("%s%d", mIronBallPartsName_s.cstr(), i);
            ksys::act::removeActorPartsActorRef(enemy->getPartsActorList(), name);
        }
    }

    mSenders.freeBuffer();
    mSentFlags.freeBuffer();
}

// NON_MATCHING: pure codegen difference; the transceiver-assignment loop schedules the actor
// pointer load and the loop counter increment differently, producing identical values.
bool AssassinBossIronBallAttack::init_(sead::Heap* heap) {
    mSenders.tryAllocBuffer(*mIronBallNum_s, heap);
    if (!mSenders.getBufferPtr())
        return false;

    mSentFlags.tryAllocBuffer(*mIronBallNum_s, heap);
    if (!mSentFlags.getBufferPtr())
        return false;

    if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
        sead::FixedSafeString<32> name;
        for (s32 i = 0; i < *mIronBallNum_s; ++i) {
            name.format("%s%d", mIronBallPartsName_s.cstr(), i);
            ksys::act::addActorPartsActorRef(enemy->getPartsActorList(), name, heap);
        }
    }

    for (s32 i = 0; i < *mIronBallNum_s; ++i)
        mSenders[i].mTransceiver = &mActor->getMessageTransceiver();

    return true;
}

void AssassinBossIronBallAttack::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    _60 = 0;
    mSentFlags.fill(false);
}

void AssassinBossIronBallAttack::leave_() {
    ksys::act::ai::Action::leave_();
}

void AssassinBossIronBallAttack::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
}

void AssassinBossIronBallAttack::calcAddAngle(sead::Vector3f* out) {
    *out = sead::Vector3f::zero;
}

void AssassinBossIronBallAttack::calcTargetPos(sead::Vector3f* out) {
    mActor->getMtx().getTranslation(*out);
}

// NON_MATCHING: pure codegen difference; instruction scheduling and register allocation (the
// minimum-distance select order, a reload of the actor pointer for the payload link and the
// target-link address computation) differ while the computed values are identical.
void AssassinBossIronBallAttack::calc_() {
    if (!mActor->getASList()->invokeSequenceCallback(0x47, nullptr, 0, 0,
                                                     &ksys::as::getASEventForFirstSlot, 0, true))
        return;

    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    sead::FixedSafeString<32> name;
    s32 nearest = -1;
    f32 nearest_dist = sead::Mathf::maxNumber();

    for (s32 i = 0; i < *mIronBallNum_s; ++i) {
        if (mSentFlags[i])
            continue;

        name.format("%s%d", mIronBallPartsName_s.cstr(), i);
        auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);

        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(&link, &accessor);

        const sead::Vector3f& ball_pos = accessor.getActorMtx().getTranslation();
        const sead::Vector3f& target_pos = enemy->getTargetInfo().mPosition;
        const f32 dx = ball_pos.x - target_pos.x;
        const f32 dy = ball_pos.y - target_pos.y;
        const f32 dz = ball_pos.z - target_pos.z;
        const f32 dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);

        if (nearest_dist > dist) {
            nearest = i;
            nearest_dist = dist;
        }
    }

    name.format("%s%d", mIronBallPartsName_s.cstr(), nearest);
    auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);

    sead::Vector3f add_angle;
    calcAddAngle(&add_angle);
    sead::Vector3f center_pos;
    calcTargetPos(&center_pos);

    auto& sender = mSenders[nearest];
    const sead::Vector3f ball_pos = mActor->getMtx().getTranslation();
    const s32 attack_type = *mAttackType_s;

    sender.mPayload.mLock.lock();
    sender.mPayload.mLink.acquire(mActor, false);
    sender.mPayload.mOwnerLink = enemy->getTargetInfo().mTargetLink;
    sender.mPayload.mWaitTime = 0;
    sender.mPayload.mBallPos = ball_pos;
    sender.mPayload.mAngle = add_angle;
    sender.mPayload.mCommand = attack_type;
    sender.mPayload.mCenterPos = center_pos;
    sender.mPayload.mLevel = 0;
    sender.mPayload.mLock.unlock();
    mSenders[nearest].sendMessageToProcLink(&link, true);
    mSentFlags[nearest] = true;
}

}  // namespace uking::action
