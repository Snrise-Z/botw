#include "Game/Actor/AI/aiOctarockHideEscape.h"

#include <limits>
#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

OctarockHideEscape::OctarockHideEscape(const InitArg& arg) : OctarockHideEscapeBase(arg) {}

OctarockHideEscape::~OctarockHideEscape() = default;

bool OctarockHideEscape::init_(sead::Heap* heap) {
    return OctarockHideEscapeBase::init_(heap);
}

void OctarockHideEscape::enter_(ksys::act::ai::InlineParamPack* params) {
    OctarockHideEscapeBase::enter_(params);
}

void OctarockHideEscape::changeToMove() {
    sleepCalcChildAndShowModel();
    sead::Vector3f pos;
    findEscapePos(&pos, *mTargetPos_d, *mEscapeDist_s);
    mEscapePos = pos;

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(pos, "TargetPos", -1);
    changeChild("移動", &pack);
}

// NON_MATCHING: the compiler shares the best-distance comparison between clear and blocked
// paths and selects the result vector before copying it, rather than copying each case separately.
void OctarockHideEscape::findEscapePos(sead::Vector3f* out, const sead::Vector3f& target,
                                       f32 distance) const {
    const auto pos = mActor->getMtx().getTranslation();
    auto dir = target - pos;
    dir.y = 0.0f;
    dir.normalize();
    if (dir == sead::Vector3f(0.0f, 0.0f, 0.0f))
        dir = sead::Vector3f::ez;

    constexpr f32 nan = std::numeric_limits<f32>::quiet_NaN();
    sead::Vector3f best{nan, nan, nan};
    f32 best_distance = 0.0f;
    const f32 step = sead::Mathf::pi() / 4;
    f32 angle = 0.0f;
    f32 delta = step;
    do {
        auto candidate = dir;
        sead::rotateY(&candidate, angle);
        candidate *= distance;
        candidate += target;
        sead::Vector3f hit;
        const bool clear = act::checkNavMeshLineOfSightFromPosToPos(-1.0f, -1.0f, mActor, pos,
                                                                    candidate, &hit, -1);
        f32 dist = distance;
        if (!clear) {
            const auto diff = hit - target;
            dist = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
        }
        if (dist > best_distance) {
            best = clear ? candidate : hit;
            best_distance = dist;
            if (clear)
                break;
        }

        // Alternate sides, moving one more step away from the initial direction each pair.
        angle += delta;
        delta = -sead::Mathf::sign(delta) * (sead::Mathf::abs(delta) + step);
    } while (sead::Mathf::abs(angle) <= sead::Mathf::pi());

    *out = best.isNan() ? pos : best;
}

void OctarockHideEscape::leave_() {
    OctarockHideEscapeBase::leave_();
}

void OctarockHideEscape::loadParams_() {
    OctarockHideEscapeBase::loadParams_();
    getStaticParam(&mEscapeDist_s, "EscapeDist");
}

}  // namespace uking::ai
