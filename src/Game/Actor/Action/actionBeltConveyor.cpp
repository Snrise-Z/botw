#include "Game/Actor/Action/actionBeltConveyor.h"

#include <math/seadBoundBox.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/System/actActorBodyHitList.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorContactCollector.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

// NON_MATCHING: the compiler schedules the independent stores that zero the member fields in a
// different order; the same stores are emitted and the code is otherwise identical. Codegen only.
BeltConveyor::BeltConveyor(const InitArg& arg) : ksys::act::ai::Action(arg) {}

BeltConveyor::~BeltConveyor() = default;

bool BeltConveyor::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void BeltConveyor::enter_(ksys::act::ai::InlineParamPack* params) {
    mBeltHeight = 0.0f;
    if (auto* body = mActor->getMainBody()) {
        sead::BoundBox3f aabb;
        body->getAabbInLocal(&aabb);
        mBeltHeight = aabb.getHalfSizeY() + aabb.getCenter().y;
    }

    calcConveyorVelocity();

    if (auto* collector =
            sead::DynamicCast<ksys::act::ActorContactCollector>(mActor->getContactCollector())) {
        if (auto* body_hits = collector->getBodyHitList())
            body_hits->mContactCallback = &beltConveyorContactCallback;
    }

    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    mActor->getASList()->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setRate,
                                                *mRotateSpeed_m * *mASRate_s);
}

void BeltConveyor::leave_() {
    if (auto* collector =
            sead::DynamicCast<ksys::act::ActorContactCollector>(mActor->getContactCollector())) {
        if (auto* body_hits = collector->getBodyHitList())
            body_hits->mContactCallback = nullptr;
    }
}

void BeltConveyor::loadParams_() {
    getStaticParam(&mASRate_s, "ASRate");
    getStaticParam(&mIsReverse_s, "IsReverse");
    getStaticParam(&mASName_s, "ASName");
    getMapUnitParam(&mRotateSpeed_m, "RotateSpeed");
}

void BeltConveyor::calc_() {
    calcConveyorVelocity();
}

void BeltConveyor::calcConveyorVelocity() {
    mActor->getMtx().getBase(mBeltDir, 0);
    mBeltDir.normalize();

    mActor->getMtx().getBase(mBeltNormal, 1);
    mBeltNormal.normalize();

    const f32 rate = (*mIsReverse_s ? -*mRotateSpeed_m : *mRotateSpeed_m) / 30.0f;
    mBeltDir *= rate;

    mVelocity = mBeltDir * ksys::VFR::instance()->getRawDeltaFrame();
}

}  // namespace uking::action
