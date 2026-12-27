#include "Game/Actor/Action/actionASPlaySimpleAnmDriven.h"

#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

ASPlaySimpleAnmDriven::ASPlaySimpleAnmDriven(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ASPlaySimpleAnmDriven::~ASPlaySimpleAnmDriven() = default;

bool ASPlaySimpleAnmDriven::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ASPlaySimpleAnmDriven::enter_(ksys::act::ai::InlineParamPack*) {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    auto* model = actor->getModel();
    const auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    const f32 blend = enemy && enemy->shouldSkipASBlend() ? 0.0f : -1.0f;
    playAS(mASName_s.cstr(), *mIsIgnoreSame_s, 0, 0, blend);
    if (as_list && model)
        as_list->setAnimDrivenBoneName("Root");
    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
}

void ASPlaySimpleAnmDriven::leave_() {
    auto* actor = mActor;
    if (auto* body = actor->getMainBody()) {
        body->setLinearVelocity(sead::Vector3f::zero);
        body->setAngularVelocity(sead::Vector3f::zero);
    }
    if (*mResetTransBoneOnLeave_s) {
        if (auto* as_list = actor->getASList())
            as_list->updateBoneIndex();
    }
}

void ASPlaySimpleAnmDriven::loadParams_() {
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mResetTransBoneOnLeave_s, "ResetTransBoneOnLeave");
    getStaticParam(&mASName_s, "ASName");
}

void ASPlaySimpleAnmDriven::calc_() {
    auto* actor = mActor;
    auto* as_list = actor->getASList();
    auto* body = actor->getMainBody();
    auto* cc = actor->getCharacterController();
    auto move = sead::Vector3f::zero;
    auto rot = sead::Vector3f::zero;
    if (as_list) {
        move.set(as_list->getAnimDrivenMoveVec());
        rot.set(as_list->getAnimDrivenRotVec());
    }

    sead::Matrix34f mtx;
    mtx = actor->getMtx();
    move.rotate(mtx);
    rot.rotate(mtx);
    if (cc) {
        act::setCharacterControllerFrameVelocity(cc, move);
        act::setCharacterControllerFrameAngularVelocity(cc, rot);
    } else if (body) {
        act::setRigidBodyFrameVelocity(body, move);
        act::setRigidBodyFrameAngularVelocity(body, rot);
    } else {
        const f32 delta = ksys::VFR::instance()->getDeltaFrame();
        rot *= delta;
        sead::Matrix34f rotation;
        rotation.makeR(rot);
        auto pos = mtx.getTranslation();
        move *= delta;
        pos += move;
        mtx.setTranslation(pos);
        mtx.setMul(mtx, rotation);
        actor->setMtx(mtx, false, true);
    }

    if (isFinishedAS(0, 0)) {
        if (body && !cc) {
            body->setLinearVelocity(sead::Vector3f::zero);
            body->setAngularVelocity(sead::Vector3f::zero);
        }
        setFinished();
    }
}

}  // namespace uking::action
