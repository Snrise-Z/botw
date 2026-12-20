#include "Game/Actor/AI/aiReflectableEscape.h"

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/World/worldManager.h"

namespace uking::ai {

ReflectableEscape::ReflectableEscape(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

ReflectableEscape::~ReflectableEscape() = default;

bool ReflectableEscape::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void ReflectableEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    mEscapeTimer.reset(*mEscapeTimer_s);
    calcEscapePos(&mEscapePos, mTargetPos_d, *mEscapeDist_s);

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mEscapePos, "TargetPos", -1);
    changeChild("移動", &pack);
}

void ReflectableEscape::leave_() {
    ksys::act::ai::Ai::leave_();
}

void ReflectableEscape::loadParams_() {
    getStaticParam(&mEscapeDist_s, "EscapeDist");
    getStaticParam(&mNearDist_s, "NearDist");
    getStaticParam(&mEscapeTimer_s, "EscapeTimer");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

// NON_MATCHING: pure codegen difference. The fallback direction is negated with a sign-bit xor in
// the original and with a floating-point negate here, which costs one extra callee-saved register;
// the same vectors, normalization, distance and stores are computed.
void ReflectableEscape::calcEscapePos(sead::Vector3f* out, const sead::Vector3f* target_pos,
                                      f32 dist) {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
    sead::Vector3f dir = actor_pos - *target_pos;
    dir.y = 0.0f;
    dir.normalize();
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
        dir = mActor->getMtx().getBase(2);
        dir.normalize();
        dir = -dir;
    }

    const f32 target_dist = (actor_pos - *target_pos).length();
    const f32 offset = target_dist > dist * 2.0f ? -dist : dist;
    *out = actor_pos + dir * offset;
}

// NON_MATCHING: pure codegen difference. The direction components are assigned to different
// registers and two component differences are rematerialized; the same normalizations, dot
// products and comparisons are performed.
bool ReflectableEscape::isFacingTargetAndEscapePosTowardTarget() {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    sead::Vector3f forward = mActor->getMtx().getBase(2);
    forward.y = 0.0f;
    forward.normalize();

    sead::Vector3f to_target = *mTargetPos_d - actor_pos;
    to_target.y = 0.0f;
    to_target.normalize();

    const f32 threshold = sead::Mathf::cos(sead::Mathf::deg2rad(60.0f));
    if (forward.dot(to_target) >= threshold) {
        sead::Vector3f to_escape = mEscapePos - actor_pos;
        to_escape.y = 0.0f;
        to_escape.normalize();
        return to_target.dot(to_escape) >= threshold;
    }
    return false;
}

// NON_MATCHING: pure codegen difference. The timer comparison is scheduled at a different point
// and the vector loads and register assignments differ; the control flow, conditions, calls and
// child changes are identical.
void ReflectableEscape::calc_() {
    auto* child = getCurrentChild();

    if (mEscapeTimer.value > sead::Mathf::epsilon() &&
        !ksys::world::Manager::instance()->isAocField())
        mEscapeTimer.update();

    const bool ended = child->isFinished() || child->isFailed();
    if (mEscapeTimer.value > sead::Mathf::epsilon()) {
        if (ended) {
            if (isCurrentChild("反転")) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mEscapePos, "TargetPos", -1);
                changeChild("移動", &pack);
                return;
            }

            if (child->isFinished()) {
                calcEscapePos(&mEscapePos, mTargetPos_d, *mEscapeDist_s);
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(mEscapePos, "TargetPos", -1);
                changeChild("移動", &pack);
                return;
            }

            sead::Vector3f hit_pos{};
            sead::Vector3f pos = mEscapePos;
            if (!uking::act::checkNavMeshLineOfSightToTargetSimpleMaybe(mActor, &mEscapePos,
                                                                        &hit_pos, -1))
                pos = hit_pos;
            calcEscapePos(&mEscapePos, &pos, *mEscapeDist_s);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mEscapePos, "TargetPos", -1);
            changeChild("反転", &pack);
            return;
        }

        if (!child->isChangeable())
            return;
        if (!isCurrentChild("移動"))
            return;

        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        sead::Vector3f target_diff = *mTargetPos_d - actor_pos;
        target_diff.y = 0.0f;
        if (target_diff.length() <= *mNearDist_s && isFacingTargetAndEscapePosTowardTarget()) {
            calcEscapePos(&mEscapePos, mTargetPos_d, *mEscapeDist_s);
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(mEscapePos, "TargetPos", -1);
            changeChild("反転", &pack);
            return;
        }

        sead::Vector3f forward = mActor->getMtx().getBase(2);
        forward.y = 0.0f;
        forward.normalize();

        sead::Vector3f escape_dir = mEscapePos - actor_pos;
        escape_dir.y = 0.0f;
        const f32 escape_dist = escape_dir.length();
        if (escape_dist >= sead::Mathf::epsilon()) {
            if (escape_dist >= 2.0f)
                return;
            escape_dir.normalize();
            if (forward.dot(escape_dir) < sead::Mathf::cos(sead::Mathf::deg2rad(60.0f)))
                return;
        }

        calcEscapePos(&mEscapePos, mTargetPos_d, *mEscapeDist_s);
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mEscapePos, "TargetPos", -1);
        changeChild("移動", &pack);
        return;
    }

    if (ended || child->isChangeable())
        setFinished();
}

}  // namespace uking::ai
