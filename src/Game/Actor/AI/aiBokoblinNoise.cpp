#include "Game/Actor/AI/aiBokoblinNoise.h"

#include <random/seadGlobalRandom.h>
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

BokoblinNoise::BokoblinNoise(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

bool BokoblinNoise::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void BokoblinNoise::enter_(ksys::act::ai::InlineParamPack* params) {
    if (static_cast<s32>(sead::GlobalRandom::instance()->getU32(100)) < *mEnterNoiseRate_s) {
        mContinueNum = sead::GlobalRandom::instance()->getU32(*mMaxContinueNum_s) + 1;

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("囃し立てる", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("待機", &pack);
    }
}

void BokoblinNoise::leave_() {
    ksys::act::ai::Ai::leave_();
}

void BokoblinNoise::calc_() {
    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (!isCurrentChild("囃し立てる")) {
            const s32 max_continue_num = *mMaxContinueNum_s;
            mContinueNum = sead::GlobalRandom::instance()->getU32(max_continue_num) + 1;

            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("囃し立てる", &pack);
        } else if (--mContinueNum <= 0) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("待機", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mTargetPos_d, "TargetPos", -1);
            changeChild("囃し立てる", &pack);
        }
    }

    child->getDynamicParamImpl<sead::Vector3f>(
        mTargetPos_d, "TargetPos",
        &ksys::act::ai::ParamPack::setAITreeVariable<sead::Vector3f, ksys::AIDefParamType::Vec3>);
}

bool BokoblinNoise::isChangeable() const {
    auto* child = getCurrentChild();
    if (child->isChangeable())
        return true;

    if (!isCurrentChild("囃し立てる"))
        return false;

    child = getCurrentChild();
    return child->isFinished() || child->isFailed();
}

void BokoblinNoise::loadParams_() {
    getStaticParam(&mMaxContinueNum_s, "MaxContinueNum");
    getStaticParam(&mEnterNoiseRate_s, "EnterNoiseRate");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
