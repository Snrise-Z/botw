#include "Game/Actor/Action/actionMoveByAnimeDrivenCheckNavMesh.h"

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

MoveByAnimeDrivenCheckNavMesh::MoveByAnimeDrivenCheckNavMesh(const InitArg& arg)
    : MoveByAnimeDriven(arg) {}

MoveByAnimeDrivenCheckNavMesh::~MoveByAnimeDrivenCheckNavMesh() = default;

bool MoveByAnimeDrivenCheckNavMesh::init_(sead::Heap* heap) {
    return MoveByAnimeDriven::init_(heap);
}

void MoveByAnimeDrivenCheckNavMesh::enter_(ksys::act::ai::InlineParamPack* params) {
    MoveByAnimeDriven::enter_(params);
}

void MoveByAnimeDrivenCheckNavMesh::leave_() {
    MoveByAnimeDriven::leave_();
}

void MoveByAnimeDrivenCheckNavMesh::loadParams_() {
    MoveByAnimeDriven::loadParams_();
}

void MoveByAnimeDrivenCheckNavMesh::calc_() {
    MoveByAnimeDriven::calc_();
}

void MoveByAnimeDrivenCheckNavMesh::applyAnimDrivenMotion() {
    auto* as_list = mActor->getASList();
    auto* cc = mActor->getCharacterController();
    if (!as_list || !cc)
        return;

    auto dir = as_list->getAnimDrivenMoveVec();
    auto angular_velocity = as_list->getAnimDrivenRotVec();
    dir.rotate(mActor->getMtx());
    const f32 length = dir.normalize();
    if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f)
        dir = cc->mVelocity;

    if (!act::checkNavMeshLineOfSightAlongDir(length, mActor, dir, nullptr, 1, nullptr)) {
        MoveByAnimeDriven::applyAnimDrivenMotion();
        return;
    }
    cc->setSpeedScale(1.0f);
    cc->setVelocityScale(0.0f);
    cc->setRequestedVelocity(cc->mVelocity);
    cc->setSpeed(0.0f);
    angular_velocity *= 30.0f;
    cc->setAngularVelocity(angular_velocity);
}

}  // namespace uking::action
