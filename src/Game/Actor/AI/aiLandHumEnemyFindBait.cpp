#include "Game/Actor/AI/aiLandHumEnemyFindBait.h"

#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

LandHumEnemyFindBait::LandHumEnemyFindBait(const InitArg& arg) : NavMove(arg) {}

LandHumEnemyFindBait::~LandHumEnemyFindBait() = default;

void LandHumEnemyFindBait::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMove::enter_(params);
}

void LandHumEnemyFindBait::leave_() {
    NavMove::leave_();
}

void LandHumEnemyFindBait::loadParams_() {
    NavMove::loadParams_();
    getStaticParam(&mRepathTime_s, "RepathTime");
    getDynamicParam(&mTargetBait_d, "TargetBait");
    getDynamicParam(&mIsNotice_d, "IsNotice");
    getStaticParam(&mIsDropWeapon_s, "IsDropWeapon");
    getStaticParam(&mIsValidForceNeck_s, "IsValidForceNeck");
}

void LandHumEnemyFindBait::changeToNoticeChild() {
    auto pos = sead::Vector3f::zero;
    if (mTargetBait_d->hasProc()) {
        ksys::act::ActorLinkConstDataAccess bait;
        ksys::act::acquireActor(mTargetBait_d, &bait);
        bait.getActorMtx().getTranslation(pos);
    }
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("気づき", &pack);
}

void LandHumEnemyFindBait::changeToAnger() {
    s32 time = mMinAngerTime;
    if (time != mMaxAngerTime)
        time = sead::GlobalRandom::instance()->getS32Range(time, mMaxAngerTime);
    mAngerTimer = static_cast<f32>(time);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mTargetPos, "TargetPos", -1);
    changeChild("怒り", &pack);
}

}  // namespace uking::ai
