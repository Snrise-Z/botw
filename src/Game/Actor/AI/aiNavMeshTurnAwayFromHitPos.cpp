#include "Game/Actor/AI/aiNavMeshTurnAwayFromHitPos.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"

namespace uking::ai {

NavMeshTurnAwayFromHitPos::NavMeshTurnAwayFromHitPos(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

NavMeshTurnAwayFromHitPos::~NavMeshTurnAwayFromHitPos() = default;

bool NavMeshTurnAwayFromHitPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void NavMeshTurnAwayFromHitPos::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::phys::NavMeshCharacter* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    nav_mesh->setGoalDir(sead::Vector3f::zero);
    findClearTurnDir();

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(mClearTurnDir, "TargetPos", -1);
    changeChild("回転", &pack);
}

void NavMeshTurnAwayFromHitPos::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: clang lays the local vectors and the spilled actor position out in a different
// order (a 0x20 byte larger frame), materialises the fallback nav mesh position with an extra
// memory copy instead of a fused negation, and assigns the rotation matrix's constant entries to a
// different set of registers; the computed clear turn direction and move target are identical.
void NavMeshTurnAwayFromHitPos::findClearTurnDir() {
    const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();

    // Direction that points away from the hit position, projected on the ground plane.
    sead::Vector3f away_dir(actor_pos.x - mHitPos_d->x, 0.0f, actor_pos.z - mHitPos_d->z);
    away_dir.normalize();

    // Direction that points towards the target position, projected on the ground plane.
    sead::Vector3f target_dir(mTargetPos_d->x - actor_pos.x, 0.0f, mTargetPos_d->z - actor_pos.z);
    target_dir.normalize();

    ksys::phys::NavMeshCharacter* nav_mesh = mActor->getNavMeshCharacter();
    if (!nav_mesh) {
        setFailed();
        return;
    }

    // Start from a direction that mostly points towards the target but is biased away from the hit
    // position.
    sead::Vector3f dir = away_dir * 0.25f + target_dir * 0.75f;
    dir.normalize();

    if (dir.isNan()) {
        dir = nav_mesh->getPosition();
        dir.negate();
    }

    // Rotate towards the side of the target the direction is already on.
    const f32 side = dir.cross(target_dir).dot(sead::Vector3f::ey);
    const f32 angle = sead::Mathf::pi() / *mNumLOSCheckMax_s * (side > 0.0f ? 1.0f : -1.0f);

    sead::Matrix33f rot;
    rot.makeR(sead::Vector3f(0.0f, angle, 0.0f));

    const s32 num_checks = *mNumLOSCheckMax_s;
    for (s32 i = 0; i < num_checks; ++i) {
        sead::Vector3f hit_pos_on_nav_mesh;
        if (uking::act::checkNavMeshLineOfSightFromPos(&hit_pos_on_nav_mesh, nav_mesh, dir,
                                                       *mLOSCheckLength_s, 10.0f)) {
            mClearTurnDir = actor_pos + dir * *mLOSCheckLength_s;
            return;
        }

        dir *= rot;
    }

    mClearTurnDir = dir;
}

void NavMeshTurnAwayFromHitPos::calc_() {
    if (isFinished() || isFailed())
        return;

    ksys::act::ai::ActionBase* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (child->isFinished() || child->isFailed()) {
        if (child->isFailed()) {
            setFailed();
            return;
        }

        if (!isCurrentChild("回転") || !*mMoveToSafePosAfterTurn_s) {
            setFinished();
            return;
        }

        ksys::act::ai::InlineParamPack pack;
        pack.addVec3(mClearTurnDir, "TargetPos", -1);
        changeChild("移動", &pack);
    }
}

void NavMeshTurnAwayFromHitPos::loadParams_() {
    getStaticParam(&mNumLOSCheckMax_s, "NumLOSCheckMax");
    getStaticParam(&mLOSCheckLength_s, "LOSCheckLength");
    getStaticParam(&mMoveToSafePosAfterTurn_s, "MoveToSafePosAfterTurn");
    getDynamicParam(&mHitPos_d, "HitPos");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
