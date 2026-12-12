#include "Game/Actor/AI/aiEnemyNoticeSound.h"

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EnemyNoticeSound::EnemyNoticeSound(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyNoticeSound::~EnemyNoticeSound() = default;

void EnemyNoticeSound::enter_(ksys::act::ai::InlineParamPack* params) {
    getActor()->getActorFlags2().set(ksys::act::Actor::ActorFlag2::_1000000);
    getActor()->getActorFlags2().reset(ksys::act::Actor::ActorFlag2::_2000000);
    mTimer = 30.0f;
    changeToNotice();
}

void EnemyNoticeSound::calc_() {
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
        if (isCurrentChild("気づき")) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("行動", &pack);
        } else if (getCurrentChild()->isFinished()) {
            setFinished();
        } else {
            setFailed();
        }
    }

    getCurrentChild()->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

void EnemyNoticeSound::changeToNotice() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("気づき", &pack);
}

void EnemyNoticeSound::changeToNoticeChildMaybe() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("気づき", &pack);
}

void EnemyNoticeSound::changeToActionChild() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("行動", &pack);
}

void EnemyNoticeSound::updateLookAt() {
    if (isCurrentChild("気づき")) {
        const sead::Vector3f pos = *mTargetPos_d;
        setBoneControlLookAtPosWithOffset(getActor(), pos);
    } else {
        clearBoneControlLookAt(getActor());
    }
}

void EnemyNoticeSound::leave_() {
    clearBoneControlLookAt(getActor());
}

void EnemyNoticeSound::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool EnemyNoticeSound::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;
    if (!isCurrentChild("行動"))
        return false;
    return getCurrentChild()->isFinished();
}

}  // namespace uking::ai
