#include "Game/Actor/AI/aiWizzrobeRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

WizzrobeRoam::WizzrobeRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

WizzrobeRoam::~WizzrobeRoam() = default;

bool WizzrobeRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void WizzrobeRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void WizzrobeRoam::changeToMove() {
    ++mMoveCount;
    const auto target = calcRandomMoveTargetPos();
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: the compiler computes the signed step from the random high bit without the
// original branch between increment and decrement.
void WizzrobeRoam::changeToChangeAltitudeChild() {
    s32 level = mHeightLevel;
    if (*mMexHeightLevel_s > 0) {
        if (level == 0)
            ++level;
        else if (level == *mMexHeightLevel_s)
            --level;
        else {
            const s32 step = sead::GlobalRandom::instance()->getBool() ? 1 : -1;
            level = s32(u32(level) + u32(step));
        }
    }

    auto target = mActor->getMtx().getTranslation();
    target.y = mCentralPos_d->y + static_cast<f32>(level) * *mHeightOffset_s;
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target, "TargetPos", -1);
    changeChild("高度変化", &pack);
}

// NON_MATCHING: the compiler keeps the candidate components in registers across each raycast and
// replaces them directly on a hit, avoiding copies and branches around the distance checks.
sead::Vector3f WizzrobeRoam::calcRandomMoveTargetPos() const {
    auto from = mActor->getMtx().getTranslation();
    from.y += 0.1f;
    const f32 angle = static_cast<f32>(sead::GlobalRandom::instance()->getU32(360)) / 360.0f *
                      (2.0f * sead::Mathf::pi());
    const f32 radius = *mTerritoryRadius_s +
                       sead::GlobalRandom::instance()->getF32Range(0.0f, *mTerritoryRadiusRnd_s);

    const auto get_target = [&](f32 yaw) {
        const f32 x = sead::Mathf::cos(yaw) * radius;
        const f32 z = sead::Mathf::sin(yaw) * radius;
        auto target = *mCentralPos_d;
        target.x += x;
        target.y += static_cast<f32>(mHeightLevel) * *mHeightOffset_s;
        target.z += z;
        sead::Vector3f hit;
        if (raycastTerrainWithActorGroup(from, target, &hit))
            return hit;
        return target;
    };
    const auto too_close = [&](const sead::Vector3f& target) {
        const auto delta = target - mActor->getMtx().getTranslation();
        return sead::Mathf::sqrt(delta.x * delta.x + delta.z * delta.z) < *mRetryLength_s;
    };

    auto target = get_target(angle);
    if (too_close(target)) {
        target = get_target(angle + sead::Mathf::pi());
        if (too_close(target))
            return mActor->getMtx().getTranslation();
    }
    return target;
}

void WizzrobeRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void WizzrobeRoam::loadParams_() {
    getStaticParam(&mMoveCountMin_s, "MoveCountMin");
    getStaticParam(&mMoveCountMax_s, "MoveCountMax");
    getStaticParam(&mChangeHeightPer_s, "ChangeHeightPer");
    getStaticParam(&mMexHeightLevel_s, "MexHeightLevel");
    getStaticParam(&mTerritoryRadius_s, "TerritoryRadius");
    getStaticParam(&mTerritoryRadiusRnd_s, "TerritoryRadiusRnd");
    getStaticParam(&mRetryLength_s, "RetryLength");
    getStaticParam(&mHeightOffset_s, "HeightOffset");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getAITreeVariable(&mWizzrobeMagicWeatherUnit_a, "WizzrobeMagicWeatherUnit");
}

}  // namespace uking::ai
