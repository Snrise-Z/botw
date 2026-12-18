#include "Game/Actor/AI/aiKeeseRoam.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/RayCastHelper.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

KeeseRoam::KeeseRoam(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

KeeseRoam::~KeeseRoam() = default;

bool KeeseRoam::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: the roam target local and the parameter pack are assigned different stack slots
// than in the original. This is codegen-only; the values and control flow are identical.
void KeeseRoam::enter_(ksys::act::ai::InlineParamPack* params) {
    mWaitingToRetry = false;
    mRetryWaitTimer = 8;

    sead::Vector3f target_pos;
    if (!pickRoamTargetPos(&target_pos)) {
        changeChild("待機");
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(target_pos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void KeeseRoam::leave_() {
    ksys::act::ai::Ai::leave_();
}

void KeeseRoam::loadParams_() {
    getStaticParam(&mMinOffsetY_s, "MinOffsetY");
    getStaticParam(&mMaxOffsetY_s, "MaxOffsetY");
    getStaticParam(&mRoamRadius_s, "RoamRadius");
    getStaticParam(&mMinMoveDist_s, "MinMoveDist");
    getStaticParam(&mMaxMoveDist_s, "MaxMoveDist");
    getStaticParam(&mNoWaitRatio_s, "NoWaitRatio");
    getDynamicParam(&mCentralPos_d, "CentralPos");
}

// NON_MATCHING: the actor position, roam offset and raycast hit position locals are assigned
// different stack slots and registers, and the arithmetic and float comparisons are scheduled in a
// different order. This is codegen-only; the values and result are identical. The random-angle
// multiplier is the original's 0x40490FDA (3.1415926f), which is one ULP below sead::Mathf::pi().
bool KeeseRoam::pickRoamTargetPos(sead::Vector3f* pos) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();

    f32 dx = actor_pos.x - mCentralPos_d->x;
    f32 dy = actor_pos.y - mCentralPos_d->y;
    f32 dz = actor_pos.z - mCentralPos_d->z;

    const f32 dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
    if (dist > 0.0f) {
        const f32 inv_dist = 1.0f / dist;
        dx *= inv_dist;
        dz *= inv_dist;
    }

    f32 angle = sead::Mathf::atan2(dx, dz);
    angle += sead::GlobalRandom::instance()->getF32() * 3.1415926f + sead::Mathf::pi() / 2;
    angle = sead::Mathf::roundAngle(angle);

    sead::Vector3f offset;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = *mRoamRadius_s;

    f32 offset_y;
    if (sead::GlobalRandom::instance()->getF32Range(*mMinOffsetY_s, *mMaxOffsetY_s) >= dy) {
        offset_y = sead::GlobalRandom::instance()->getF32Range(0.0f, *mMaxOffsetY_s);
    } else {
        offset_y = sead::GlobalRandom::instance()->getF32Range(*mMinOffsetY_s, 0.0f);
    }

    sead::rotateY(&offset, angle);
    offset.y += offset_y;
    offset += *mCentralPos_d;

    f32 tx = offset.x - actor_pos.x;
    f32 ty = offset.y - actor_pos.y;
    f32 tz = offset.z - actor_pos.z;

    const f32 target_dist = sead::Mathf::sqrt(tx * tx + ty * ty + tz * tz);
    if (target_dist > 0.0f) {
        const f32 inv_dist = 1.0f / target_dist;
        tx *= inv_dist;
        ty *= inv_dist;
        tz *= inv_dist;
    }

    if (target_dist > *mMaxMoveDist_s) {
        offset.x = actor_pos.x + tx * *mMaxMoveDist_s;
        offset.y = actor_pos.y + ty * *mMaxMoveDist_s;
        offset.z = actor_pos.z + tz * *mMaxMoveDist_s;
    } else if (target_dist < *mMinMoveDist_s) {
        return false;
    }

    sead::Vector3f hit_pos;
    if (uking::act::raycastEntityGroundAndWaterWithYOffset(actor_pos, offset, &hit_pos, nullptr,
                                                           nullptr, 0.0f)) {
        const f32 hx = hit_pos.x - actor_pos.x;
        const f32 hy = hit_pos.y - actor_pos.y;
        const f32 hz = hit_pos.z - actor_pos.z;
        if (hx * hx + hy * hy + hz * hz <= *mMinMoveDist_s * *mMinMoveDist_s)
            return false;
        offset = hit_pos;
    }

    *pos = offset;
    return true;
}

void KeeseRoam::calc_() {
    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("待機")) {
            if (changeToMoveChild(2))
                return;

            mWaitingToRetry = true;
            mRetryWaitTimer = 8;
        } else {
            if (sead::GlobalRandom::instance()->getF32Range(0.0f, 1.0f) < *mNoWaitRatio_s) {
                if (changeToMoveChild(2))
                    return;
            }
            mWaitingToRetry = false;
        }

        changeChild("待機");
    } else if (child->isChangeable() && mWaitingToRetry && isCurrentChild("待機")) {
        if (mRetryWaitTimer <= 0)
            changeToMoveChild(1);
        else
            --mRetryWaitTimer;
    }
}

// NON_MATCHING: the roam target local and the parameter pack are assigned different stack slots
// than in the original. This is codegen-only; the values and control flow are identical.
bool KeeseRoam::changeToMoveChild(s32 count) {
    for (s32 i = 0; i < count; ++i) {
        sead::Vector3f target_pos;
        if (pickRoamTargetPos(&target_pos)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(target_pos, "TargetPos", -1);
            changeChild("移動", &pack);
            return true;
        }
    }

    return false;
}

}  // namespace uking::ai
