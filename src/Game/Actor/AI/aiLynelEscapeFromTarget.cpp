#include "Game/Actor/AI/aiLynelEscapeFromTarget.h"

#include <math/seadMathCalcCommon.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/seadVectorUtil.h"

namespace uking::ai {

LynelEscapeFromTarget::LynelEscapeFromTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

LynelEscapeFromTarget::~LynelEscapeFromTarget() = default;

bool LynelEscapeFromTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

// NON_MATCHING: pure codegen difference. The compiler addresses the local escape vector and the
// inline param pack through the frame pointer instead of the stack pointer; the stores, calls and
// control flow are identical.
void LynelEscapeFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 keep_time = *mKeepTime_s;
    mKeepTimeMin = keep_time;
    mKeepTimeMax = keep_time;
    mKeepTimer = static_cast<f32>(keep_time);

    sead::Vector3f escape_pos;
    if (tryCalcEscapePosWithRotations(&escape_pos)) {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(escape_pos, "TargetPos", -1);
        changeChild("逃走移動", &pack);
    } else {
        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(*mTargetPos_d, "TargetPos", -1);
        changeChild("逃走不能", &pack);
    }
}

void LynelEscapeFromTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference. The compiler orders the finish/fail blocks differently and
// keeps the current child and keep timer in different registers; the arithmetic, comparisons and
// control flow are identical.
void LynelEscapeFromTarget::calc_() {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
    const f32 dist = (actor_pos - *mTargetPos_d).length();
    const f32 space_dist_min = *mSpaceDistMin_s;

    sead::Vector3f escape_pos;

    if (dist > space_dist_min) {
        ksys::Timer::update(&mKeepTimer, -1.0f);
    } else if (mKeepTimeMax != mKeepTimeMin) {
        mKeepTimer = static_cast<f32>(
            sead::GlobalRandom::instance()->getS32Range(mKeepTimeMin, mKeepTimeMax));
    }

    auto* child = getCurrentChild();
    if (child->isFinished() || child->isFailed()) {
        if (isCurrentChild("逃走移動")) {
            if (dist > space_dist_min || child->isFinished())
                setFinished();
            else
                setFailed();
        } else if (isCurrentChild("逃走不能")) {
            if (dist <= space_dist_min) {
                if (tryCalcEscapePosWithRotations(&escape_pos)) {
                    ksys::act::ai::InlineParamPack pack;
                    pack.addVec3(escape_pos, "TargetPos", -1);
                    changeChild("逃走移動", &pack);
                } else {
                    setFailed();
                }
            } else {
                setFinished();
            }
        }
        return;
    }

    if (!child->isChangeable())
        return;

    if (mKeepTimer <= 0.0f) {
        setFinished();
        return;
    }

    if (isCurrentChild("逃走不能")) {
        if (tryCalcEscapePosWithRotations(&escape_pos)) {
            ksys::act::ai::InlineParamPack pack;
            pack.addVec3(escape_pos, "TargetPos", -1);
            changeChild("逃走移動", &pack);
        }
    }
}

// NON_MATCHING: pure codegen difference. The compiler keeps the actor position components live
// while building the direction vector instead of reloading them from the stack; the arithmetic and
// control flow are identical.
bool LynelEscapeFromTarget::tryCalcEscapePosWithRotations(sead::Vector3f* out) {
    const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();

    sead::Vector3f dir = actor_pos - *mTargetPos_d;
    dir.y = 0.0f;
    dir.normalize();

    if (calcEscapePosAlongNavMesh(out, actor_pos, dir))
        return true;

    sead::rotateY(&dir, sead::Mathf::pi() / 4);
    if (calcEscapePosAlongNavMesh(out, actor_pos, dir))
        return true;

    sead::rotateY(&dir, -sead::Mathf::pi() / 2);
    return calcEscapePosAlongNavMesh(out, actor_pos, dir);
}

// NON_MATCHING: pure codegen difference. The compiler schedules the direction/target arithmetic
// and the result copies in a different order and keeps the vectors in different registers; the
// computed values and control flow are identical.
bool LynelEscapeFromTarget::calcEscapePosAlongNavMesh(sead::Vector3f* out,
                                                      const sead::Vector3f& from,
                                                      const sead::Vector3f& dir) {
    const sead::Vector3f to = from + dir * *mSpaceDist_s;

    sead::Vector3f hit_pos;
    if (uking::act::checkNavMeshLineOfSightFromPosToPos(-1.0f, -1.0f, getActor(), from, to,
                                                        &hit_pos, -1)) {
        *out = to;
        return true;
    }

    if ((hit_pos - from).length() > *mMoveDistMin_s) {
        *out = hit_pos;
        return true;
    }

    return false;
}

void LynelEscapeFromTarget::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mSpaceDistMin_s, "SpaceDistMin");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getStaticParam(&mMoveDistMin_s, "MoveDistMin");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
