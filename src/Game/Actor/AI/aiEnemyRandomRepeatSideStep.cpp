#include "Game/Actor/AI/aiEnemyRandomRepeatSideStep.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/AI/aiIsEnemyOrAwarenessSearchTargetFilter.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"

namespace uking::ai {

EnemyRandomRepeatSideStep::EnemyRandomRepeatSideStep(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

EnemyRandomRepeatSideStep::~EnemyRandomRepeatSideStep() = default;

// NON_MATCHING: pure codegen difference. The compiler keeps the truncated repeat count in a
// register and compares it after shifting it instead of sign-extending it into a scratch register,
// and it assigns different stack offsets to the side step position, the parameter name temporary
// and the inline parameter pack. The calls, comparisons and stored values are identical.
void EnemyRandomRepeatSideStep::enter_(ksys::act::ai::InlineParamPack* params) {
    mStepIntervalMin = 5.0f;
    mStepIntervalMax = 5.0f;
    mStepIntervalTimer = -1.0f;

    sead::Vector3f side_step_pos;
    const s32 max_repeat_num = *mMaxRepeatNum_s;
    if (max_repeat_num < 1 || max_repeat_num <= *mMinRepeatNum_s) {
        mRepeatNum = 0;
    } else {
        mRepeatNum = static_cast<s8>(
            sead::GlobalRandom::instance()->getS32Range(*mMinRepeatNum_s, max_repeat_num + 1));

        if (mRepeatNum >= 1) {
            if (findSideStepPos(&side_step_pos)) {
                ksys::act::ai::InlineParamPack pack;
                pack.addVec3(side_step_pos, "TargetPos", -1);
                changeChild("サイドステップ", &pack);
                return;
            }
        }
    }

    changeChild("待機", nullptr);
    setFailed();
}

// NON_MATCHING: pure codegen difference. Every stack offset differs by 0x10 because the compiler
// assigns the side step position, the parameter name temporary and the inline parameter pack to
// other stack slots; the instructions, calls and stored values are otherwise identical.
void EnemyRandomRepeatSideStep::calc_() {
    sead::Vector3f side_step_pos;

    const ksys::act::ai::ActionBase* child = getCurrentChild();
    if (!child->isFinished() && !child->isFailed())
        return;

    if (!isCurrentChild("サイドステップ"))
        return;

    if (ksys::act::Actor* actor = getActor()) {
        const sead::Vector3f& target_pos = *mTargetPos_d;
        const sead::Vector3f actor_pos = actor->getMtx().getTranslation();

        const f32 dist_x = target_pos.x - actor_pos.x;
        const f32 dist_z = target_pos.z - actor_pos.z;
        const f32 dist = sead::Mathf::sqrt(dist_x * dist_x + dist_z * dist_z);

        const f32 max_dist =
            *mBaseDist_s + *mOutDist_s + uking::act::getWeaponAttackRange(actor, *mWeaponIdx_s);
        if (dist >= max_dist) {
            setFailed();
            return;
        }
    }

    if (--mRepeatNum <= 0) {
        setFinished();
        return;
    }

    if (!findSideStepPos(&side_step_pos)) {
        setFailed();
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(side_step_pos, "TargetPos", -1);
    changeChild("サイドステップ", &pack);
}

bool EnemyRandomRepeatSideStep::isFinished() const {
    if (mFlags.isOn(Flag::Finished))
        return true;

    if (mRepeatNum > 1)
        return false;

    if (!isCurrentChild("サイドステップ"))
        return false;

    return getCurrentChild()->isFinished();
}

bool EnemyRandomRepeatSideStep::isChangeable() const {
    return getCurrentChild()->isChangeable();
}

// NON_MATCHING: pure codegen difference. The compiler lays out the two blocks that clear an entry
// of the validity array in the opposite order (so one of them needs an extra branch), keeps the
// vertical distance limit in a register instead of reloading it, and assigns different scratch
// registers to the rotation and normalisation temporaries. The calls, comparisons and stored
// values are identical.
bool EnemyRandomRepeatSideStep::findSideStepPos(sead::Vector3f* out_pos) {
    const sead::Matrix34f& mtx = getActor()->getMtx();

    // The horizontal direction the actor is facing.
    sead::Vector3f dir(mtx.m[0][2], 0.0f, mtx.m[2][2]);
    dir.normalize();

    const sead::Vector3f angle = sead::Vector3f::ey * *mStepAngle_s;

    // Both side step directions: in front of the actor, turned by StepAngle to either side.
    sead::Matrix33f rot;
    sead::Vector3f dirs[2];

    rot.makeR(angle);
    dirs[0] = dir;
    dirs[0].rotate(rot);
    dirs[0].normalize();

    rot.makeR(-angle);
    dirs[1] = dir;
    dirs[1].rotate(rot);
    dirs[1].normalize();

    bool is_valid[2] = {true, true};
    sead::Vector3f positions[2];

    for (s32 i = 0; i < 2; ++i) {
        const sead::Vector3f actor_pos = getActor()->getMtx().getTranslation();
        positions[i] = actor_pos + dirs[i] * *mStepDist_s;

        if (!uking::act::checkNavMeshLineOfSightFromPosToPos(-1.0f, -1.0f, getActor(), actor_pos,
                                                             positions[i], nullptr, -1)) {
            is_valid[i] = false;
            continue;
        }

        ksys::act::AwarenessInstance* awareness = getActor()->getAwareness();
        if (!awareness)
            continue;

        // Reject the position if an enemy is too close to the actor in that direction.
        IsEnemyOrAwarenessSearchTargetFilter filter;
        while (ksys::act::AwarenessSource* source =
                   awareness->getSourcePool().getNextSource(&filter)) {
            const sead::Vector3f source_pos = source->getMtx().getTranslation();
            if (sead::Mathf::abs(source_pos.y - actor_pos.y) > 3.0f)
                continue;

            sead::Vector3f diff = source_pos - actor_pos;
            diff.y = 0.0f;
            const f32 dist = sead::Mathf::sqrt(diff.x * diff.x + diff.z * diff.z);
            diff.normalize();

            if (diff.dot(dirs[i]) < 0.0f)
                continue;
            if (dist > *mStepDist_s * 2.0f)
                continue;

            is_valid[i] = false;
            break;
        }
    }

    if (is_valid[0]) {
        *out_pos = positions[0];
        if (!is_valid[1] || !sead::GlobalRandom::instance()->getBool())
            return true;
    } else if (!is_valid[1]) {
        return false;
    }

    *out_pos = positions[1];
    return true;
}

void EnemyRandomRepeatSideStep::loadParams_() {
    getStaticParam(&mMinRepeatNum_s, "MinRepeatNum");
    getStaticParam(&mMaxRepeatNum_s, "MaxRepeatNum");
    getStaticParam(&mStepDist_s, "StepDist");
    getStaticParam(&mStepAngle_s, "StepAngle");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mBaseDist_s, "BaseDist");
    getStaticParam(&mOutDist_s, "OutDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
