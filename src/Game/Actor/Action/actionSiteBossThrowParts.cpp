#include "Game/Actor/Action/actionSiteBossThrowParts.h"

#include <random/seadGlobalRandom.h>
#include "KingSystem/System/VFR.h"

namespace uking::action {

SiteBossThrowParts::SiteBossThrowParts(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SiteBossThrowParts::~SiteBossThrowParts() = default;

bool SiteBossThrowParts::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SiteBossThrowParts::enter_(ksys::act::ai::InlineParamPack*) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mPrevTargetPos = *mTargetPos_d;
}

void SiteBossThrowParts::leave_() {
    ksys::act::ai::Action::leave_();
}

void SiteBossThrowParts::loadParams_() {
    getStaticParam(&mIgniteSpeed_s, "IgniteSpeed");
    getStaticParam(&mMaxNoiseDist_s, "MaxNoiseDist");
    getStaticParam(&mOffsetHeight_s, "OffsetHeight");
    getStaticParam(&mPredictionFrame_s, "PredictionFrame");
    getStaticParam(&mIsCalcNextPos_s, "IsCalcNextPos");
    getStaticParam(&mIsCheckPlayerAround_s, "IsCheckPlayerAround");
    getStaticParam(&mBaseNode_s, "BaseNode");
    getStaticParam(&mPartsName_s, "PartsName");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mIgniteOffset_s, "IgniteOffset");
    getStaticParam(&mIgniteRotate_s, "IgniteRotate");
    getStaticParam(&mIgniteRotSpeed_s, "IgniteRotSpeed");
    getStaticParam(&mDirMinAngle_s, "DirMinAngle");
    getStaticParam(&mDirMaxAngle_s, "DirMaxAngle");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mIgniteBaseProcHandle_d, "IgniteBaseProcHandle");
}

void SiteBossThrowParts::calc_() {
    ksys::act::ai::Action::calc_();
}

bool SiteBossThrowParts::calcPredictedTargetPos(sead::Vector3f* pos) {
    const auto target = *mTargetPos_d;
    sead::Vector3f dir = target - mPrevTargetPos;
    dir.y = 0.0f;
    if ((dir.x != 0.0f || dir.z != 0.0f) && dir.normalize() > 0.01f) {
        f32 frames = 0.5f;
        if (*mPredictionFrame_s > frames)
            frames = sead::GlobalRandom::instance()->getF32Range(frames, *mPredictionFrame_s);
        *pos = target + dir * frames * ksys::VFR::instance()->getDeltaFrame();
        return true;
    }

    *pos = target;
    return false;
}

bool SiteBossThrowParts::isFinished() const {
    return isFinishedAS(0, 0);
}

const sead::Vector3f* SiteBossThrowParts::getIgniteOffset() {
    return mIgniteOffset_s;
}

const sead::Vector3f* SiteBossThrowParts::getIgniteRotate() {
    return mIgniteRotate_s;
}

const sead::SafeString& SiteBossThrowParts::getPartsName() {
    return mPartsName_s;
}

}  // namespace uking::action
