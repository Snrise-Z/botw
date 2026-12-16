#include "Game/Actor/Action/actionAssassinBossIronMagicChargeShot.h"

#include "Game/Actor/Action/actionMessageSenderBallOperateMaybe.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

AssassinBossIronMagicChargeShot::AssassinBossIronMagicChargeShot(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

AssassinBossIronMagicChargeShot::~AssassinBossIronMagicChargeShot() {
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
bool AssassinBossIronMagicChargeShot::init_(sead::Heap* heap) {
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

void AssassinBossIronMagicChargeShot::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
    mSentFlags.fill(false);
    _68 = 0;
}

void AssassinBossIronMagicChargeShot::leave_() {
    ksys::act::ai::Action::leave_();
}

void AssassinBossIronMagicChargeShot::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mAttackType_s, "AttackType");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mLevel2AttackLifeRatio_s, "Level2AttackLifeRatio");
}

// NON_MATCHING: pure codegen difference; the sender setup is scheduled and register-allocated
// differently (the parts link is kept in memory and the attack type is loaded earlier in the
// original) and the second spin-lock block is ordered differently, while every stored value and
// call argument is identical.
void AssassinBossIronMagicChargeShot::calc_() {
    s32 life = 1;
    if (auto* life_ptr = mActor->getLife())
        life = *life_ptr;

    // Request the stronger attack level once the boss' life has dropped below the threshold.
    const s32 level = static_cast<f32>(life) <=
                      static_cast<f32>(mActor->getMaxLife()) * *mLevel2AttackLifeRatio_s;

    // The charge "omen" animation: notify every iron ball before the shot is fired.
    auto* as_list = mActor->getASList();
    if (as_list->invokeSequenceCallback(0x37, nullptr, 0, 0, &ksys::as::startASCallback1, 0,
                                        true)) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            sead::FixedSafeString<32> name;
            for (s32 i = 0; i < *mIronBallNum_s; ++i) {
                name.format("%s%d", mIronBallPartsName_s.cstr(), i);
                auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);

                auto& sender = mSenders[i];
                auto* actor = mActor;
                const sead::Vector3f pos = actor->getMtx().getTranslation();
                sender.mPayload.mLock.lock();
                sender.mPayload.mLink.acquire(actor, false);
                sender.mPayload.mOwnerLink = enemy->getTargetInfo().mTargetLink;
                sender.mPayload.mWaitTime = 0;
                sender.mPayload.mBallPos = pos;
                sender.mPayload.mAngle = sead::Vector3f::zero;
                sender.mPayload.mCenterPos = pos;
                sender.mPayload.mCommand = 8;  // 8: the "omen" warning command
                sender.mPayload.mLevel = level;
                sender.mPayload.mLock.unlock();
                mSenders[i].sendMessageToProcLink(&link, true);
            }
        }
    }

    // The shot itself: operate a single iron ball that has not been used yet.
    if (as_list->invokeSequenceCallback(0x47, nullptr, 0, 0, &ksys::as::startASCallback1, 0,
                                        true)) {
        if (auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor)) {
            sead::FixedSafeString<32> name;
            for (s32 i = 0; i < *mIronBallNum_s; ++i) {
                if (mSentFlags[i])
                    continue;

                name.format("%s%d", mIronBallPartsName_s.cstr(), i);
                auto& link = ksys::act::getActorPartsActor(enemy->getPartsActorList(), name);

                auto& sender = mSenders[i];
                auto* actor = mActor;
                const sead::Vector3f pos = actor->getMtx().getTranslation();
                sender.mPayload.mLock.lock();
                sender.mPayload.mLink.acquire(actor, false);
                sender.mPayload.mOwnerLink = enemy->getTargetInfo().mTargetLink;
                sender.mPayload.mWaitTime = 0;
                sender.mPayload.mBallPos = pos;
                sender.mPayload.mAngle = sead::Vector3f::zero;
                sender.mPayload.mCenterPos = pos;
                sender.mPayload.mCommand = *mAttackType_s;
                sender.mPayload.mLevel = level;
                sender.mPayload.mLock.unlock();
                mSenders[i].sendMessageToProcLink(&link, true);
                mSentFlags[i] = true;
                break;
            }
        }
    }
}

}  // namespace uking::action
