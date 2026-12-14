#include "Game/Actor/AI/aiSetTargetPosForAngryKokko.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

SetTargetPosForAngryKokko::SetTargetPosForAngryKokko(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SetTargetPosForAngryKokko::~SetTargetPosForAngryKokko() = default;

bool SetTargetPosForAngryKokko::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SetTargetPosForAngryKokko::enter_(ksys::act::ai::InlineParamPack* params) {
    mNumUpdates = 0;

    sead::Vector3f target_pos;
    if (!calcNextTargetPos(&target_pos))
        mActor->getMtx().getTranslation(target_pos);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("子アクション", &pack);
}

void SetTargetPosForAngryKokko::leave_() {
    ksys::act::ai::Ai::leave_();
}

bool SetTargetPosForAngryKokko::calcNextTargetPos(sead::Vector3f* out) {
    if (mNumUpdates > *mMaxUpdateNum_s)
        return false;

    sead::Vector3f self_pos;
    mActor->getMtx().getTranslation(self_pos);

    ksys::act::ActorLinkConstDataAccess accessor;
    sead::Vector3f target_pos;
    if (ksys::act::acquireActor(mTargetActor_d, &accessor)) {
        if (ksys::act::isEnemyProfile(accessor))
            target_pos = ksys::act::acc::getField44C_Vec3(accessor);
        else
            target_pos = accessor.getActorMtx().getTranslation();
    } else {
        target_pos = self_pos + mActor->getMtx().getBase(2);
    }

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
    ++mNumUpdates;

    return true;
}

void SetTargetPosForAngryKokko::calc_() {
    mTimer.update();

    if (*mUpdateTargetInterval_s < 0)
        return;

    if (mTimer.value <= sead::Mathf::epsilon()) {
        sead::Vector3f target_pos;
        if (calcNextTargetPos(&target_pos))
            getCurrentChild()->setDynamicParam(target_pos, "TargetPos");
    }
}

bool SetTargetPosForAngryKokko::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool SetTargetPosForAngryKokko::isFinished() const {
    return getCurrentChild()->isFinished();
}

void SetTargetPosForAngryKokko::loadParams_() {
    getStaticParam(&mUpdateTargetInterval_s, "UpdateTargetInterval");
    getStaticParam(&mMaxUpdateNum_s, "MaxUpdateNum");
    getStaticParam(&mAddLength_s, "AddLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getStaticParam(&mRandRange_s, "RandRange");
    getStaticParam(&mRandRate_s, "RandRate");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

}  // namespace uking::ai
