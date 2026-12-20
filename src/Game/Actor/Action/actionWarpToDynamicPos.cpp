#include "Game/Actor/Action/actionWarpToDynamicPos.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

WarpToDynamicPos::WarpToDynamicPos(const InitArg& arg) : ksys::act::ai::Action(arg) {}

WarpToDynamicPos::~WarpToDynamicPos() = default;

bool WarpToDynamicPos::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: only register allocation, stack frame layout and store scheduling differ; the
// same basis matrix is built and the same calls are made in the same order. Codegen only.
void WarpToDynamicPos::enter_(ksys::act::ai::InlineParamPack* params) {
    const sead::Vector3f fwd = *mTargetFoward_d;
    sead::Vector3f right = sead::Vector3f::ey.cross(fwd);
    right.normalize();

    sead::Matrix34f mtx;
    mtx.setBase(0, right);
    mtx.setBase(1, sead::Vector3f::ey);
    mtx.setBase(2, fwd);
    mtx.setTranslation(*mTargetPos_d);

    mActor->setMtx(mtx, true, true);
    mActor->onMtxUpdated();

    if (auto* controller = mActor->getCharacterController())
        controller->updateVelocity(mtx.getBase(2));

    mFlags.set(Flag::Changeable);
    setFinished();
}

void WarpToDynamicPos::leave_() {
    ksys::act::ai::Action::leave_();
}

void WarpToDynamicPos::loadParams_() {
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetFoward_d, "TargetFoward");
}

void WarpToDynamicPos::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
