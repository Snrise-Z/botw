#include "Game/Actor/Action/actionHideBarrelCarried.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/RigidBody/physRigidBodyCylinder.h"

namespace uking::action {

HideBarrelCarried::HideBarrelCarried(const InitArg& arg)
    : Carried(arg), mVertexA(0.0f, 0.0f, 0.0f), mVertexB(0.0f, 0.0f, 0.0f) {}

HideBarrelCarried::~HideBarrelCarried() = default;

bool HideBarrelCarried::init_(sead::Heap* heap) {
    return Carried::init_(heap);
}

void HideBarrelCarried::enter_(ksys::act::ai::InlineParamPack* params) {
    if (auto* body = sead::DynamicCast<ksys::phys::CylinderRigidBody>(mActor->getMainBody())) {
        body->getVertices(&mVertexA, &mVertexB);

        sead::Vector3f a = mVertexA;
        sead::Vector3f b = mVertexB;
        if (a.y < b.y)
            a.y += *mCutLength_s;
        else
            b.y += *mCutLength_s;

        body->setVertices(a, b);
    }

    Carried::enter_(params);
}

void HideBarrelCarried::leave_() {
    if (auto* body = sead::DynamicCast<ksys::phys::CylinderRigidBody>(mActor->getMainBody())) {
        body->setVertices(mVertexA, mVertexB);
    }

    Carried::leave_();
}

void HideBarrelCarried::loadParams_() {
    Carried::loadParams_();
    getStaticParam(&mCutLength_s, "CutLength");
}

void HideBarrelCarried::calc_() {
    Carried::calc_();
}

}  // namespace uking::action
