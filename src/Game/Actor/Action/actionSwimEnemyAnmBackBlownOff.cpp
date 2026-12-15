#include "Game/Actor/Action/actionSwimEnemyAnmBackBlownOff.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

SwimEnemyAnmBackBlownOff::SwimEnemyAnmBackBlownOff(const InitArg& arg)
    : SwimEnemyBlownOffBase(arg) {}

SwimEnemyAnmBackBlownOff::~SwimEnemyAnmBackBlownOff() {
    // Without an optimization barrier the compiler folds this destructor into the base
    // class's and drops the vtable pointer store; the original emits it.
    asm("");
}

bool SwimEnemyAnmBackBlownOff::init_(sead::Heap* heap) {
    return SwimEnemyBlownOffBase::init_(heap);
}

// NON_MATCHING: the original copies the position vector into the argument slot for makeDirMtx's
// by-value position parameter, whereas the current declaration takes it by reference.
void SwimEnemyAnmBackBlownOff::enter_(ksys::act::ai::InlineParamPack* params) {
    SwimEnemyBlownOffBase::enter_(params);
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    if (!cc)
        return;

    mBlownOffDir.set(-cc->mVelocity.x, -cc->mVelocity.y, -cc->mVelocity.z);

    sead::Vector3f pos;
    cc->getPosition(&pos);
    sead::Matrix34f dir_mtx;
    ksys::util::makeDirMtx(dir_mtx, mBlownOffDir, sead::Vector3f::ey, pos, false);
}

// NON_MATCHING: the compiler computes the address of the second direction component separately
// instead of reusing the base it already formed for the first one.
void SwimEnemyAnmBackBlownOff::updateBlownOffMotion() {
    ksys::phys::CharacterController* cc = mActor->getCharacterController();
    if (!cc)
        return;

    uking::act::dampCharacterControllerVelocityExceptAlongDir(cc, cc->mLinearVelocity,
                                                              *mPosReduceRatio_s);

    const sead::Vector3f& blown_off_dir = mBlownOffDir;
    if (blown_off_dir.x == 0.0f && blown_off_dir.z == 0.0f) {
        uking::act::dampCharacterControllerAngularVelocity(cc, *mRotReduceRatio_s);
        return;
    }

    sead::Vector3f dir(-cc->mLinearVelocity.x, -cc->mLinearVelocity.y, -cc->mLinearVelocity.z);
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
    uking::act::rotateMtx33TowardsDirAtSpeed(&mRotationMtx, mBlownOffDir, dir, true, *mRotSpeed_s);
    uking::act::setCharacterControllerRotationMatrix(&mRotationMtx, cc);
}

void SwimEnemyAnmBackBlownOff::leave_() {
    SwimEnemyBlownOffBase::leave_();
}

void SwimEnemyAnmBackBlownOff::loadParams_() {
    SwimEnemyBlownOffBase::loadParams_();
    getStaticParam(&mRotSpeed_s, "RotSpeed");
}

void SwimEnemyAnmBackBlownOff::calc_() {
    SwimEnemyBlownOffBase::calc_();
}

}  // namespace uking::action
