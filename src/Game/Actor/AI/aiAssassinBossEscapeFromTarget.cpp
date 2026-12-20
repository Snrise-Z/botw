#include "Game/Actor/AI/aiAssassinBossEscapeFromTarget.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Map/mapObject.h"
#include "KingSystem/Map/mapObjectLink.h"

namespace uking::ai {

AssassinBossEscapeFromTarget::AssassinBossEscapeFromTarget(const InitArg& arg)
    : SimpleEscapeFromTarget(arg) {}

AssassinBossEscapeFromTarget::~AssassinBossEscapeFromTarget() {
    ;
}

bool AssassinBossEscapeFromTarget::init_(sead::Heap* heap) {
    return SimpleEscapeFromTarget::init_(heap);
}

void AssassinBossEscapeFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    resolveAnchorPos();
    SimpleEscapeFromTarget::enter_(params);
}

void AssassinBossEscapeFromTarget::leave_() {
    SimpleEscapeFromTarget::leave_();
}

bool AssassinBossEscapeFromTarget::isChangeable() const {
    return false;
}

void AssassinBossEscapeFromTarget::resolveAnchorPos() {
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

void AssassinBossEscapeFromTarget::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("後退移動完了")) {
            if (child->isFinished())
                setFinished();
            else
                setFailed();
        } else if (isFarFromTargetPosXZ()) {
            if (isCurrentChild("後退不能移動")) {
                setFinished();
                return;
            }
        } else if (isCurrentChild("後退不能移動")) {
            changeToBackwardMove();
            return;
        }
    } else if (child->isChangeable()) {
        // The child is still running; the base class below updates the escape target position.
    }

    if (!isCurrentChild("後退移動完了"))
        SimpleEscapeFromTarget::calc_();
}

bool AssassinBossEscapeFromTarget::onEscapeDestNotFound() {
    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("後退不能移動", &pack);
    return true;
}

void AssassinBossEscapeFromTarget::finishWithResult(bool) {
    if (!isCurrentChild("後退移動"))
        return;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(*mTargetPos_d, "TargetPos", -1);
    changeChild("後退移動完了", &pack);
}

void AssassinBossEscapeFromTarget::updateEscapeTargetPos() {
    if (isCurrentChild("後退不能移動") || isCurrentChild("後退移動完了")) {
        getCurrentChild()->setDynamicParam(*mTargetPos_d, "TargetPos");
        return;
    }

    SimpleEscapeFromTarget::updateEscapeTargetPos();
}

// NON_MATCHING: the compiler negates the escape direction through the rotation angle instead of
// negating the direction vector when the dot product is positive, keeps the sign in a general
// register instead of converting it to a float first, and orders the normalization temporaries
// differently. The calls, comparisons and stored values are identical.
void AssassinBossEscapeFromTarget::calcEscapeDir(sead::Vector3f* dir) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();

    sead::Vector3f to_target(*mTargetPos_d);
    to_target.y = 0.0f;
    to_target.x -= actor_pos.x;
    to_target.z -= actor_pos.z;
    to_target.normalize();

    const f32 dx = mAnchorPos.x - actor_pos.x;
    const f32 dz = mAnchorPos.z - actor_pos.z;
    const f32 anchor_dist = sead::Mathf::sqrt(dx * dx + dz * dz);

    // Perpendicular to the direction from the actor to the anchor.
    sead::Vector3f escape_dir(-dz, 0.0f, dx);
    escape_dir.normalize();

    s32 sign = 1;
    if (to_target.dot(escape_dir) > 0.0f) {
        escape_dir.negate();
        sign = -1;
    }

    f32 angle;
    if (anchor_dist > 50.0f) {
        angle = static_cast<f32>(sign) * 20.0f;
    } else if (anchor_dist > 40.0f) {
        angle = static_cast<f32>(sign) * 10.0f;
    } else if (anchor_dist >= 23.0f) {
        const f32 random = sead::GlobalRandom::instance()->getF32() * 17.0f + 23.0f;
        angle = static_cast<f32>(random >= anchor_dist ? -sign : sign) * 5.0f;
    } else {
        angle = static_cast<f32>(-sign) * 10.0f;
    }

    sead::Matrix33f mtx;
    mtx.makeR(sead::Vector3f(0.0f, sead::Mathf::deg2rad(angle), 0.0f));
    dir->rotate(mtx);
}

// NON_MATCHING: the compiler merges the actor position components into a pair store and assigns
// different registers to the normalization and rotation temporaries. The calls, comparisons and
// stored values are identical.
void AssassinBossEscapeFromTarget::rotateEscapeDir(sead::Vector3f* dir, s32 step) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();

    sead::Vector3f hit_pos;
    const sead::Vector3f dir_copy(*dir);
    if (uking::act::checkNavMeshLineOfSightFromPosAlongDir2Maybe(
            *mCheckDist_s, -1.0f, -1.0f, -1.0f, getActor(), actor_pos, dir_copy, &hit_pos, -1))
        return;

    sead::Vector3f to_anchor = mAnchorPos - actor_pos;
    to_anchor.normalize();

    s32 sign = dir->dot(to_anchor) > 0.0f ? 1 : -1;

    const f32 hit_dist = (mAnchorPos.x - hit_pos.x) * (mAnchorPos.x - hit_pos.x) +
                         (mAnchorPos.z - hit_pos.z) * (mAnchorPos.z - hit_pos.z);
    const f32 actor_dist = (mAnchorPos.x - actor_pos.x) * (mAnchorPos.x - actor_pos.x) +
                           (mAnchorPos.z - actor_pos.z) * (mAnchorPos.z - actor_pos.z);
    if (hit_dist > actor_dist)
        sign = -sign;

    const f32 angle = sead::Mathf::deg2rad(static_cast<f32>(sign * step) * 10.0f);

    sead::Matrix33f mtx;
    mtx.makeR(sead::Vector3f(0.0f, angle, 0.0f));
    dir->rotate(mtx);
}

// NON_MATCHING: the compiler merges the actor position components into a pair store; the rest of
// the function is identical.
bool AssassinBossEscapeFromTarget::isEscapeDirReachable(const sead::Vector3f& dir) {
    const sead::Vector3f pos = getActor()->getMtx().getTranslation();

    return uking::act::checkNavMeshLineOfSightFromPosAlongDir2Maybe(
        *mCheckDist_s, -1.0f, -1.0f, -1.0f, getActor(), pos, dir, nullptr, -1);
}

// NON_MATCHING: the compiler keeps the parameter name string in a different callee-saved
// register, which also changes the stack frame size, and computes the address of CheckDist's
// pointer at the second call instead of ahead of the AnchorName lookup. The two getStaticParam
// calls and their arguments are identical.
void AssassinBossEscapeFromTarget::loadParams_() {
    SimpleEscapeFromTarget::loadParams_();
    getStaticParam(&mAnchorName_s, "AnchorName");
    getStaticParam(&mCheckDist_s, "CheckDist");
}

}  // namespace uking::ai
