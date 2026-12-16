#include "Game/Actor/AI/aiAssassinBossFirstBattleMove.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::ai {

AssassinBossFirstBattleMove::AssassinBossFirstBattleMove(const InitArg& arg)
    : ksys::act::ai::Ai(arg) {}

AssassinBossFirstBattleMove::~AssassinBossFirstBattleMove() {
    ;
}

bool AssassinBossFirstBattleMove::init_(sead::Heap* heap) {
    resolveAnchorPos();
    mWaitFrameMin = 15;
    mWaitFrameMax = 15;
    return true;
}

// NON_MATCHING: the compiler assigns the two horizontal components of the direction vector to a
// different pair of float registers and therefore also swaps which of them is squared first. The
// instruction sequence is otherwise identical, so this is a register allocation difference only.
void AssassinBossFirstBattleMove::enter_(ksys::act::ai::InlineParamPack* params) {
    if (calcAnchorDistXZ() >= *mDistXZ_s) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
        changeChild("直線接近可能", &pack);
        return;
    }

    changeToStraightLineApproachBlocked();
}

void AssassinBossFirstBattleMove::leave_() {
    ksys::act::ai::Ai::leave_();
}

void AssassinBossFirstBattleMove::loadParams_() {
    getStaticParam(&mDistXZ_s, "DistXZ");
    getStaticParam(&mCheckTargetDist_s, "CheckTargetDist");
    getStaticParam(&mTooFarXZ_s, "TooFarXZ");
    getStaticParam(&mAnchorName_s, "AnchorName");
}

bool AssassinBossFirstBattleMove::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool AssassinBossFirstBattleMove::isFinished() const {
    return getCurrentChild()->isFinished();
}

bool AssassinBossFirstBattleMove::isChangeable() const {
    if (!getCurrentChild()->isChangeable())
        return false;

    if (isCurrentChild("直進接近不能"))
        return false;

    // The enemy target position is resolved in the original code as well, although the check
    // below only needs the actor's position.
    getEnemyTargetPos(mActor);

    return !(calcDistToAnchorXZ(mActor->getMtx().getTranslation()) <= *mDistXZ_s);
}

// NON_MATCHING: the compiler keeps the (explicitly zero) vertical component of the direction
// vector in the squared length sum instead of folding it away, and hoists the enemy target
// position lookup above the current child check, which also reverses the layout of the two child
// branches. The computed values are identical, so this is a codegen difference only.
void AssassinBossFirstBattleMove::calc_() {
    auto* child = getCurrentChild();

    if (isCurrentChild("直線接近不能")) {
        if (calcAnchorDistXZ() >= *mDistXZ_s) {
            ksys::Timer::update(&mWaitTimer, -1.0f);
        } else {
            s32 wait = mWaitFrameMin;
            if (mWaitFrameMax != mWaitFrameMin)
                wait = sead::GlobalRandom::instance()->getU32(mWaitFrameMax - mWaitFrameMin) + wait;
            mWaitTimer = static_cast<f32>(wait);
        }

        if (calcDistToAnchorXZ(*getEnemyTargetPos(mActor)) > *mDistXZ_s) {
            sead::Vector3f pos;
            calcSideApproachPos(&pos);
            child->setDynamicParam(pos, "TargetPos");
        }
    } else if (calcDistToAnchorXZ(*getEnemyTargetPos(mActor)) > *mDistXZ_s) {
        child->setDynamicParam(*getEnemyTargetPos(mActor), "TargetPos");
    }

    if (!child->isChangeable())
        return;

    if (isCurrentChild("直線接近不能")) {
        if (mWaitTimer <= 0.0f) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(*getEnemyTargetPos(mActor), "TargetPos", -1);
            changeChild("直線接近可能", &pack);
        }
        return;
    }

    if (calcAnchorDistXZ() >= *mDistXZ_s)
        return;

    changeToStraightLineApproachBlocked();
}

void AssassinBossFirstBattleMove::changeToStraightLineApproachBlocked() {
    s32 wait = mWaitFrameMin;
    if (mWaitFrameMax != mWaitFrameMin)
        wait = sead::GlobalRandom::instance()->getU32(mWaitFrameMax - mWaitFrameMin) + wait;
    mWaitTimer = static_cast<f32>(wait);

    ksys::act::ai::InlineParamPack pack;

    sead::Vector3f pos;
    calcSideApproachPos(&pos);
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("直線接近不能", &pack);
}

void AssassinBossFirstBattleMove::calcSideApproachPos(sead::Vector3f* out) {
    const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);

    sead::Vector3f dir = target_pos - mAnchorPos;
    dir.y = 0.0f;
    dir.normalize();

    // A unit vector perpendicular to the direction, in the XZ plane.
    const sead::Vector3f side(-dir.z, 0.0f, dir.x);
    sead::Vector3f pos = target_pos + side * *mCheckTargetDist_s;

    const f32 anchor_dist = calcDistToAnchorXZ(pos);
    if (anchor_dist < *mDistXZ_s || *mTooFarXZ_s < anchor_dist)
        pos -= side * (*mCheckTargetDist_s * 2.0f);

    *out = pos;
}

void AssassinBossFirstBattleMove::resolveAnchorPos() {
    auto* map_object = mActor->getMapObject();
    if (map_object) {
        auto* link_data = map_object->getLinkData();
        if (link_data) {
            const s32 num = link_data->mObjects.size();
            if (num >= 1) {
                auto** objects = link_data->mObjects.getBufferPtr();
                for (s32 i = 0; i < num; ++i) {
                    if (sead::SafeString(objects[i]->getUnitConfigName()) == mAnchorName_s) {
                        const sead::Vector3f anchor_pos = objects[i]->getTranslate();
                        mAnchorPos = anchor_pos;
                        return;
                    }
                }
            }
        }
    }

    mActor->getHomePos(&mAnchorPos);
}

inline f32 AssassinBossFirstBattleMove::calcDistToAnchorXZ(const sead::Vector3f& pos) const {
    return sead::Mathf::sqrt(ksys::util::sqXZDistance(pos, mAnchorPos));
}

inline f32 AssassinBossFirstBattleMove::calcAnchorDistXZ() const {
    const sead::Vector3f target_pos = *getEnemyTargetPos(mActor);
    sead::Vector3f dir = mActor->getMtx().getTranslation() - target_pos;
    dir.y = 0.0f;
    dir.normalize();

    const sead::Vector3f pos = target_pos + dir * *mCheckTargetDist_s;
    return sead::Mathf::sqrt(ksys::util::sqXZDistance(mAnchorPos, pos));
}

}  // namespace uking::ai
