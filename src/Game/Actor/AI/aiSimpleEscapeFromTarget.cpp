#include "Game/Actor/AI/aiSimpleEscapeFromTarget.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include <random/seadGlobalRandom.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiInlineParam.h"
#include "KingSystem/Physics/NavMesh/physNavMeshCharacter.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

SimpleEscapeFromTarget::SimpleEscapeFromTarget(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

SimpleEscapeFromTarget::~SimpleEscapeFromTarget() = default;

bool SimpleEscapeFromTarget::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void SimpleEscapeFromTarget::enter_(ksys::act::ai::InlineParamPack* params) {
    const s32 keep_time = *mKeepTime_s;
    mKeepTimeMin = keep_time;
    mKeepTimeMax = keep_time;

    changeToBackwardMove();
}

void SimpleEscapeFromTarget::leave_() {
    ksys::act::ai::Ai::leave_();
}

void SimpleEscapeFromTarget::changeToBackwardMove() {
    sead::Vector3f escape_pos;

    bool nav_mesh_blocked = false;
    if (ksys::phys::NavMeshCharacter* nav_mesh = getActor()->getNavMeshCharacter())
        nav_mesh_blocked = (nav_mesh->getNavMeshInfo() & 0xffff) == 0x17;

    if (nav_mesh_blocked || !calcEscapeDestPos(&escape_pos)) {
        onEscapeDestNotFound();
        return;
    }

    ksys::act::ai::InlineParamPack pack;
    pack.addVec3(escape_pos, "TargetPos", -1);
    changeChild("後退移動", &pack);
}

// NON_MATCHING: the compiler computes the address of the keep timer once and reuses it for the
// timer update, for the store and for the comparison, instead of folding the offset into each
// access, and it picks different registers for the random range temporaries. The calls,
// comparisons and stored values are identical.
void SimpleEscapeFromTarget::calc_() {
    auto* child = getCurrentChild();
    if (!child) {
        setFailed();
        return;
    }

    if (isFarFromTargetPosXZ()) {
        ksys::Timer::update(&mKeepTimer, -1.0f);
    } else if (mKeepTimeMax != mKeepTimeMin) {
        mKeepTimer = static_cast<f32>(
            sead::GlobalRandom::instance()->getS32Range(mKeepTimeMin, mKeepTimeMax));
    } else {
        mKeepTimer = static_cast<f32>(mKeepTimeMin);
    }

    if (child->isFinished() || child->isFailed()) {
        if (!isFarFromTargetPosXZ()) {
            setFailed();
            return;
        }
        finishWithResult(child->isFinished());
    } else if (child->isChangeable() && mKeepTimer <= 0.0f) {
        finishWithResult(true);
        return;
    }

    updateEscapeTargetPos();
}

bool SimpleEscapeFromTarget::isFarFromTargetPosXZ() const {
    const sead::Vector3f target_pos = *mTargetPos_d;
    const sead::Vector3f pos = getActor()->getMtx().getTranslation();

    const f32 dist_x = target_pos.x - pos.x;
    const f32 dist_z = target_pos.z - pos.z;
    return dist_x * dist_x + dist_z * dist_z > *mSpaceDist_s * *mSpaceDist_s;
}

void SimpleEscapeFromTarget::calcEscapeDir(sead::Vector3f* dir) {
    dir->set(*mTargetPos_d);

    const sead::Vector3f& pos = getActor()->getMtx().getTranslation();
    dir->y = 0.0f;
    dir->x -= pos.x;
    dir->z -= pos.z;

    dir->normalize();
}

bool SimpleEscapeFromTarget::onEscapeDestNotFound() {
    setFailed();
    return false;
}

bool SimpleEscapeFromTarget::calcEscapeDestPos(sead::Vector3f* dest_pos) {
    sead::Vector3f escape_dir;
    calcEscapeDir(&escape_dir);

    const sead::Vector3f pos = getActor()->getMtx().getTranslation();

    // Try the direction to the target first, then that direction rotated by a few angles.
    sead::Vector3f search_dir;
    search_dir = escape_dir;
    if (!isEscapeDirReachable(search_dir)) {
        rotateEscapeDir(&search_dir, 1);
        if (!isEscapeDirReachable(search_dir)) {
            rotateEscapeDir(&search_dir, 2);
            if (!isEscapeDirReachable(search_dir)) {
                rotateEscapeDir(&search_dir, 3);
                if (!isEscapeDirReachable(search_dir))
                    return false;
            }
        }
    }

    search_dir.multScalar(*mSpaceDist_s);
    search_dir.add(pos);
    *dest_pos = search_dir;
    return true;
}

// NON_MATCHING: the compiler loads the components of the direction vector in a different order and
// assigns different float registers to the rotation terms. The arithmetic and the stores are
// identical.
void SimpleEscapeFromTarget::rotateEscapeDir(sead::Vector3f* dir, s32 step) {
    const s32 sign = (step & 1) * 2 - 1;
    const f32 angle = sead::Mathf::deg2rad(static_cast<f32>(sign * (step + 1)) * 0.5f);

    sead::Matrix33f mtx;
    mtx.makeR(sead::Vector3f(0.0f, angle, 0.0f));
    dir->rotate(mtx);
}

void SimpleEscapeFromTarget::updateEscapeTargetPos() {
    sead::Vector3f escape_pos;
    if (calcEscapeDestPos(&escape_pos)) {
        getCurrentChild()->setDynamicParam(escape_pos, "TargetPos");
        return;
    }

    if (ksys::phys::NavMeshCharacter* nav_mesh = getActor()->getNavMeshCharacter()) {
        if ((nav_mesh->getNavMeshInfo() & 0xffff) == 0x17)
            onEscapeDestNotFound();
    }
}

// NON_MATCHING: the compiler merges the stores of the actor position into one pair store and
// schedules the independent address computations of the call arguments differently. The copied and
// computed values are identical.
bool SimpleEscapeFromTarget::isEscapeDirReachable(const sead::Vector3f& dir) {
    const sead::Vector3f pos = getActor()->getMtx().getTranslation();

    sead::Vector3f to = dir;
    to.multScalar(*mSpaceDist_s);
    to.add(pos);

    return uking::act::checkNavMeshLineOfSightFromPosToPos(-1.0f, -1.0f, getActor(), pos, to,
                                                           nullptr, -1);
}

void SimpleEscapeFromTarget::finishWithResult(bool finished) {
    if (finished)
        setFinished();
    else
        setFailed();
}

void SimpleEscapeFromTarget::loadParams_() {
    getStaticParam(&mKeepTime_s, "KeepTime");
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mSpaceDist_s, "SpaceDist");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

}  // namespace uking::ai
