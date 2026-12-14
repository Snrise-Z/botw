#include "Game/Actor/AI/aiSetTargetPosToPlayer.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/Player/actPlayerInfo.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SetTargetPosToPlayer::SetTargetPosToPlayer(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SetTargetPosToPlayer::~SetTargetPosToPlayer() = default;

bool SetTargetPosToPlayer::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SetTargetPosToPlayer::enter_(ksys::act::ai::InlineParamPack* params) {
    mUpdateCount = 0;

    sead::Vector3f target_pos;
    if (!calcNextTargetPosNearPlayer(&target_pos))
        mActor->getMtx().getTranslation(target_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("子アクション", &pack);
}

void SetTargetPosToPlayer::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool SetTargetPosToPlayer::calcNextTargetPosNearPlayer(sead::Vector3f* out) {
    if (mUpdateCount > *mMaxUpdateNum_s)
        return false;

    sead::Vector3f self_pos;
    mActor->getMtx().getTranslation(self_pos);

    const sead::Vector3f& player_pos = uking::act::getPlayerPosition();
    sead::Vector3f target_pos = player_pos;
    target_pos.y += *mHeightOffset_s;

    sead::Vector3f delta = target_pos - self_pos;
    delta.normalize();
    target_pos += delta * *mAddLength_s;

    const f32 rand_range = *mRandRange_s;
    if (sead::GlobalRandom::instance()->getF32() < *mRandRate_s) {
        target_pos.x += sead::GlobalRandom::instance()->getF32Range(-rand_range, rand_range);
        target_pos.z += sead::GlobalRandom::instance()->getF32Range(-rand_range, rand_range);
    }

    *out = target_pos;

    mTimer.reset(*mUpdateTargetInterval_s + 0.5f);
    ++mUpdateCount;

    return true;
}

void SetTargetPosToPlayer::calc_() {
    mTimer.update();

    if (*mUpdateTargetInterval_s < 0)
        return;

    if (mTimer.value <= sead::Mathf::epsilon()) {
        sead::Vector3f target_pos;
        if (calcNextTargetPosNearPlayer(&target_pos))
            getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
    }
}

bool SetTargetPosToPlayer::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SetTargetPosToPlayer::isFinished() const {
    return getCurrentChild()->isFinished();
}

void SetTargetPosToPlayer::loadParams_() {
    getStaticParam(&mUpdateTargetInterval_s, "UpdateTargetInterval");
    getStaticParam(&mMaxUpdateNum_s, "MaxUpdateNum");
    getStaticParam(&mAddLength_s, "AddLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mRandRange_s, "RandRange");
    getStaticParam(&mRandRate_s, "RandRate");
}

}  // namespace uking::ai
