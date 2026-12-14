#include "Game/Actor/Action/actionMoveToTargetBase.h"

#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/Physics/System/physStaticCompoundMgr.h"
#include "KingSystem/Physics/System/physSystem.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

MoveToTargetBase::MoveToTargetBase(const InitArg& arg) : ksys::act::ai::Action(arg) {}

MoveToTargetBase::~MoveToTargetBase() = default;

bool MoveToTargetBase::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void MoveToTargetBase::enter_(ksys::act::ai::InlineParamPack* params) {
    mCurrentPos.set(*mDynStartPos_d);
    mFlags.set(Flag::Changeable);
}

void MoveToTargetBase::leave_() {
    ksys::act::ai::Action::leave_();
}

void MoveToTargetBase::loadParams_() {
    getDynamicParam(&mDynTargetPos_d, "DynTargetPos");
    getDynamicParam(&mDynStartPos_d, "DynStartPos");
}

// NON_MATCHING: pure codegen; the identity matrix is built by copying a constant out of memory
// instead of with immediate stores. All stored values are identical.
void MoveToTargetBase::calc_() {
    auto* actor = mActor;
    if (ksys::act::hasTag(actor, 0xd4adbe71)) {
        if (auto* body = actor->getMainBody())
            body->getPosition(&mCurrentPos);
    }

    if (advancePosTowardTarget(mCurrentPos, *mDynTargetPos_d))
        setFinished();

    sead::Matrix34f home_mtx;
    actor->getHomeMtx(&home_mtx);

    sead::Matrix34f mtx;
    mtx.makeIdentity();
    mtx.setTranslation(mCurrentPos);

    if (auto* body = actor->getMainBody()) {
        if (auto* sc_mgr = ksys::phys::System::instance()->getStaticCompoundMgr())
            mtx = sc_mgr->getTransformedMatrix(actor->getFieldBodyGroup(), mtx);
        home_mtx.setTranslation(mtx.getTranslation());
        body->changePositionAndRotation(home_mtx);
    }
}

// NON_MATCHING: pure codegen; only the register allocation of the difference-vector components
// differs. All operations and values are identical.
bool MoveToTargetBase::advancePosTowardTarget(sead::Vector3f& pos, const sead::Vector3f& target) {
    const f32 delta = getMoveSpeed() * ksys::VFR::instance()->getDeltaFrame();
    const f32 dx = target.x - pos.x;
    const f32 dy = target.y - pos.y;
    const f32 dz = target.z - pos.z;
    const f32 dist = sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
    if (dist <= delta) {
        pos.set(target);
        return true;
    }

    const f32 inv = 1.0f / dist;
    pos.x += delta * (dx * inv);
    pos.y += delta * (dy * inv);
    pos.z += delta * (dz * inv);
    return false;
}

}  // namespace uking::action
