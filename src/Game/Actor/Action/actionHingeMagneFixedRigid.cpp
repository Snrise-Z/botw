#include "Game/Actor/Action/actionHingeMagneFixedRigid.h"

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Physics/Constraint/physConstraint.h"
#include "KingSystem/Physics/Constraint/physHingeCs.h"
#include "KingSystem/Physics/RigidBody/physRigidBody.h"

namespace uking::action {

HingeMagneFixedRigid::HingeMagneFixedRigid(const InitArg& arg) : FixedMagneSliderBlock(arg) {}

HingeMagneFixedRigid::~HingeMagneFixedRigid() = default;

bool HingeMagneFixedRigid::init_(sead::Heap* heap) {
    return FixedMagneSliderBlock::init_(heap);
}

void HingeMagneFixedRigid::enter_(ksys::act::ai::InlineParamPack* params) {
    FixedMagneSliderBlock::enter_(params);
}

void HingeMagneFixedRigid::leave_() {
    FixedMagneSliderBlock::leave_();
}

void HingeMagneFixedRigid::createConstraint(sead::Heap* heap) {
    auto* actor = mActor;
    if (!actor)
        return;

    auto* body = actor->getMainBody();
    if (!body)
        return;

    ksys::phys::HingeCs::Param param;
    param.mBodyA = body;
    mConstraint = ksys::phys::HingeCs::make(param, heap);
}

void HingeMagneFixedRigid::setupConstraintPivot(f32 half_height,
                                                ksys::act::ActorLinkConstDataAccess& accessor) {
    auto* hinge = static_cast<ksys::phys::HingeCs*>(mConstraint);
    if (!sead::IsDerivedFrom<ksys::phys::HingeCs>(hinge))
        return;

    auto* actor = mActor;
    if (!actor)
        return;

    sead::Matrix34f home_mtx;
    ksys::act::acc::getHomeMtx(accessor, &home_mtx);

    // getMtx writes the linked actor's matrix; the translation below uses the accessor directly,
    // so this matrix is not read afterwards.
    sead::Matrix34f mtx;
    ksys::act::acc::getMtx(accessor, &mtx);

    const sead::Matrix34f& actor_mtx = accessor.getActorMtx();
    const sead::Vector3f actor_pos = actor_mtx.getTranslation();

    sead::Matrix34f body_mtx = actor->getMtx();
    sead::Matrix34f inv;
    sead::Matrix34CalcCommon<f32>::inverse(inv, body_mtx);
    const sead::Vector3f local_pos = inv * actor_pos;

    sead::Vector3f axis = sead::Vector3f::ez;
    if (local_pos.z > 0.0f)
        axis = -axis;

    const sead::Vector3f pivot_a = axis * -half_height;
    const sead::Vector3f pivot_b{home_mtx(0, 3), home_mtx(1, 3), home_mtx(2, 3)};
    const sead::Vector3f axis_b{home_mtx(0, 2), home_mtx(1, 2), home_mtx(2, 2)};

    hinge->setInBodySpace(pivot_a, pivot_b, axis, axis_b);
}

void HingeMagneFixedRigid::loadParams_() {
    FixedMagneSliderBlock::loadParams_();
}

void HingeMagneFixedRigid::calc_() {
    FixedMagneSliderBlock::calc_();
}

}  // namespace uking::action
