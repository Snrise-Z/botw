#include "Game/Actor/AI/aiEnemyNoticeActiveEnemy.h"

#include <random/seadGlobalRandom.h>
#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EnemyNoticeActiveEnemy::EnemyNoticeActiveEnemy(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNoticeActiveEnemy::~EnemyNoticeActiveEnemy() = default;

bool EnemyNoticeActiveEnemy::init_(sead::Heap* heap) {
    mNoticeTimeMin = 15;
    mNoticeTimeMax = 30;
    return true;
}

void EnemyNoticeActiveEnemy::enter_(ksys::act::ai::InlineParamPack* params) {
    s32 notice_time = mNoticeTimeMin;
    if (mNoticeTimeMax - mNoticeTimeMin != 0)
        notice_time += sead::GlobalRandom::instance()->getU32(mNoticeTimeMax - mNoticeTimeMin);
    mNoticeTime = static_cast<f32>(notice_time);

    changeToNoticeChild();
}

void EnemyNoticeActiveEnemy::changeToNoticeChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("気づき", &pack);
}

void EnemyNoticeActiveEnemy::changeToActChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    pack.addActor(*mTargetActor_d, "TargetActor", -1);
    changeChild("行動", &pack);
}

void EnemyNoticeActiveEnemy::calc_() {
    if (!isCurrentChild("気づき")) {
        ksys::Timer::update(&mTimer, -1.0f);
        if (mTimer < 0.0f) {
            getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
            getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_1000000);
        }
    }

    updateLookAt();

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("気づき"))
            changeToActChild();
        else if (child->isFinished())
            setFinished();
        else
            setFailed();
    }

    ksys::act::ActorLinkConstDataAccess access;
    ksys::act::acquireActor(mTargetActor_d, &access);
    access.getActorMtx();
    f32& notice_time = mNoticeTime;
    if (access.checkFlag2(0x19)) {
        s32 random_time = mNoticeTimeMin;
        if (mNoticeTimeMax - mNoticeTimeMin != 0)
            random_time += sead::GlobalRandom::instance()->getU32(mNoticeTimeMax - mNoticeTimeMin);
        notice_time = static_cast<f32>(random_time);
    } else {
        ksys::Timer::update(&notice_time, -1.0f);
    }

    if (child->isChangeable() && notice_time <= 0.0f) {
        setFailed();
    } else {
        getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
            mTargetPos_d, "TargetPos",
            &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f,
                                                         ksys::AIDefParamType::Vec3>);
    }
}

void EnemyNoticeActiveEnemy::updateLookAt() {
    if (isCurrentChild("気づき")) {
        ksys::act::ActorLinkConstDataAccess access;
        ksys::act::acquireActor(mTargetActor_d, &access);
        sead::Vector3f pos;
        access.getActorMtx().getTranslation(pos);
        setBoneControlLookAtPosWithOffset(getActor(), pos);
    } else {
        clearBoneControlLookAt(getActor());
    }
}

void EnemyNoticeActiveEnemy::leave_() {
    clearBoneControlLookAt(getActor());
}

void EnemyNoticeActiveEnemy::loadParams_() {
    auto* target_pos = &mTargetPos_d;
    getDynamicParam(&mTargetActor_d, "TargetActor");
    getDynamicParam(target_pos, "TargetPos");
}

bool EnemyNoticeActiveEnemy::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("行動"))
        return false;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
