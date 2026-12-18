#include "Game/Actor/AI/aiEnemyRoamSelect.h"

#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

EnemyRoamSelect::EnemyRoamSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRoamSelect::~EnemyRoamSelect() = default;

bool EnemyRoamSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool EnemyRoamSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool EnemyRoamSelect::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

bool EnemyRoamSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void EnemyRoamSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    mViewActorLink.reset();
    mViewActorReaction = -1;
    mViewActorLinked = false;
    auto& flags2 = getActor()->getActorFlags2();
    flags2.reset(ksys::act::Actor::ActorFlag2::IsAlert);
    flags2.reset(ksys::act::Actor::ActorFlag2::IsAware);
    mRelinkTimer = 0;

    // Only actors that are placed in the map can be in the "not returned" or linked children.
    if (getActor()->getMapObject() != nullptr) {
        if (isNotReturn()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mCentralPos_d, "CentralPos", -1);
            pack.addVec3(*mCentralPos_d, "TargetPos", -1);
            changeChild("未帰還", &pack);
            return;
        }

        if (hasPlacementRails(getActor())) {
            changeChild("レール移動");
            return;
        }

        if (findLinkedEnemyViewActor(this)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addActor(mViewActorLink, "TargetActor", -1);
            sead::Vector3f target_pos;
            getActorPos(&target_pos, &mViewActorLink);
            pack.addVec3(target_pos, "TargetPos", -1);
            pack.addBool(false, "IsChanged", -1);
            changeChild("小物連携", &pack);
            return;
        }
    }

    f32 grass_height = 0;
    const s32 in_grass = uking::act::getGrassHeightIfPosInGrass(
        &grass_height, getActor()->getMtx().getTranslation());
    if (*mHideGrassHeight_s >= 0 && (in_grass == 1 || grass_height > *mHideGrassHeight_s)) {
        changeChild("待ち伏せ");
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mCentralPos_d, "CentralPos", -1);
    pack.addVec3(*mCentralPos_d, "TargetPos", -1);
    changeChild("単純徘徊", &pack);
}

void EnemyRoamSelect::calc_() {
    if (!mViewActorLink.hasProc())
        mViewActorReaction = -1;

    if (!getCurrentChild()->isChangeable())
        return;

    if (hasPlacementRails(getActor())) {
        if (isCurrentChild("未帰還") && !isNotReturn())
            changeChild("レール移動");
        return;
    }

    if (isCurrentChild("待ち伏せ")) {
        f32 grass_height = 0;
        const s32 in_grass = uking::act::getGrassHeightIfPosInGrass(
            &grass_height, getActor()->getMtx().getTranslation());
        if (in_grass != 1 && grass_height < *mHideGrassHeight_s) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mCentralPos_d, "CentralPos", -1);
            pack.addVec3(*mCentralPos_d, "TargetPos", -1);
            changeChild("単純徘徊", &pack);
        }
    } else if (mViewActorLinked) {
        mViewActorLinked = false;
        findLinkedEnemyViewActor(this);
        if (mViewActorLink.hasProcInCalcState()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addActor(mViewActorLink, "TargetActor", -1);
            sead::Vector3f target_pos;
            getActorPos(&target_pos, &mViewActorLink);
            pack.addVec3(target_pos, "TargetPos", -1);
            pack.addBool(isCurrentChild("小物連携"), "IsChanged", -1);
            changeChild("小物連携", &pack);
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mCentralPos_d, "CentralPos", -1);
            pack.addVec3(*mCentralPos_d, "TargetPos", -1);
            changeChild("単純徘徊", &pack);
        }
    }

    if (isCurrentChild("小物連携")) {
        if (mViewActorLinked) {
            if (isRelinkTimerRunning()) {
                ksys::Timer::update(&mRelinkTimer, -1.0f);
                return;
            }
        } else {
            mPrevViewActorLink = mViewActorLink;
            mViewActorLinked =
                findLinkedEnemyViewActor(this) || !mViewActorLink.hasProcInCalcState();
            if (!mViewActorLinked)
                return;
            mRelinkTimer = static_cast<f32>(sead::GlobalRandom::instance()->getS32Range(7, 15));
            return;
        }

        mViewActorLinked = false;
        findLinkedEnemyViewActor(this);
        if (mViewActorLink.hasProcInCalcState()) {
            ksys::act::ai::InlineParamPack pack;
            pack.addActor(mViewActorLink, "TargetActor", -1);
            sead::Vector3f target_pos;
            getActorPos(&target_pos, &mViewActorLink);
            pack.addVec3(target_pos, "TargetPos", -1);
            pack.addBool(mPrevViewActorLink != mViewActorLink, "IsChanged", -1);
            changeChild("小物連携", &pack);
            mPrevViewActorLink = mViewActorLink;
        } else {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*mCentralPos_d, "CentralPos", -1);
            pack.addVec3(*mCentralPos_d, "TargetPos", -1);
            changeChild("単純徘徊", &pack);
        }
        return;
    }

    if (isCurrentChild("未帰還") && isNotReturn())
        return;

    if (!findLinkedEnemyViewActor(this))
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addActor(mViewActorLink, "TargetActor", -1);
    sead::Vector3f target_pos;
    getActorPos(&target_pos, &mViewActorLink);
    pack.addVec3(target_pos, "TargetPos", -1);
    pack.addBool(false, "IsChanged", -1);
    changeChild("小物連携", &pack);
}

void EnemyRoamSelect::leave_() {
    mViewActorLinked = false;
}

void EnemyRoamSelect::loadParams_() {
    getStaticParam(&mHideGrassHeight_s, "HideGrassHeight");
    getDynamicParam(&mCentralPos_d, "CentralPos");
    getStaticParam(&mNotReturnDist_s, "NotReturnDist");
}

}  // namespace uking::ai
