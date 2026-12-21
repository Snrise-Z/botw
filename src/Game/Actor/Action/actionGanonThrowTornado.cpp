#include "Game/Actor/Action/actionGanonThrowTornado.h"

#include <math/seadMathCalcCommon.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/Physics/System/physRayCastBodyQuery.h"
#include "KingSystem/Utils/MathUtil.h"

namespace uking::action {

GanonThrowTornado::GanonThrowTornado(const InitArg& arg) : ksys::act::ai::Action(arg) {}

GanonThrowTornado::~GanonThrowTornado() = default;

bool GanonThrowTornado::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void GanonThrowTornado::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mThrowCount = 0;
    uking::act::getActorRotationMatrix(&mRotationMtx, mActor);
}

void GanonThrowTornado::leave_() {
    ksys::act::ai::Action::leave_();
}

void GanonThrowTornado::loadParams_() {
    getStaticParam(&mInitVelocity_s, "InitVelocity");
    getStaticParam(&mCreateHeight_s, "CreateHeight");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mAppearOffset_s, "AppearOffset");
    getDynamicParam(&mThrowPartsName_d, "ThrowPartsName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mTargetActor_d, "TargetActor");
}

void GanonThrowTornado::calc_() {
    if (uking::ai::checkASHoldEventActive(mActor, 41, nullptr, 0, 0)) {
        uking::act::getActorRotationMatrix(&mRotationMtx, mActor);

        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const sead::Vector3f target_pos = *mTargetPos_d;
        sead::Vector3f dir = target_pos - actor_pos;
        dir.y = 0.0f;
        dir.normalize();

        uking::act::rotateMatrixTowardsDir(&mRotationMtx, dir, sead::Vector3f::ey, true, 0.08f,
                                           sead::Mathf::pi2(), 0.0f);
        uking::act::setActorRotationMatrix(&mRotationMtx, mActor);
    } else if (auto* cc = mActor->getCharacterController()) {
        cc->setAngularVelocity(sead::Vector3f::zero);
    }

    if (uking::ai::checkASTriggerEvent(mActor, 71, nullptr, 0, 0)) {
        throwTornado(mThrowCount);
        ++mThrowCount;
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

// NON_MATCHING: codegen only. The original keeps the actor's position and the target position in
// callee-saved registers across the parts-actor and spawn-offset calls and therefore has a larger
// frame, while this build spills them to the frame and schedules the matrix loads and the ray-cast
// setup in a different order. Every call, branch and computed value is identical.
void GanonThrowTornado::throwTornado(s32 index) {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return;

    ksys::act::BaseProcLink& link = getTornadoPartsActor(index);
    if (!link.hasProc())
        return;

    const sead::Vector3f& target_pos = *mTargetPos_d;

    sead::Vector3f pos = *getTornadoSpawnOffset(index);
    pos.mul(mActor->getMtx());

    ksys::phys::RayCastBodyQuery query(nullptr, ksys::phys::GroundHit::HitAll);
    query.enableLayer(ksys::phys::ContactLayer::EntityGround);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundRough);
    query.enableLayer(ksys::phys::ContactLayer::EntityGroundObject);

    const sead::Vector3f displacement(0.0f, -1.0f, 0.0f);
    query.setStartAndDisplacementScaled(pos, displacement, 12.0f);

    sead::Vector3f hit_pos = pos;
    float height;
    if (query.worldRayCast(ksys::phys::ContactLayerType::Entity)) {
        query.getHitPosition(&hit_pos);
        height = hit_pos.y;
    } else {
        height = *mCreateHeight_s;
    }
    hit_pos.y = height + 4.0f;
    pos = hit_pos;

    sead::Vector3f dir = target_pos - pos;
    dir.normalize();

    sead::Matrix34f mtx;
    ksys::util::makeMtxFromForwardAndUp(&mtx, dir, sead::Vector3f::ey, pos);
    dir *= *mInitVelocity_s;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    accessor.setProperties(mtx, &dir, nullptr, nullptr, false, 0, -1);
}

// NON_MATCHING: codegen only. The original tail-calls getActorPartsActor from the parts-actor
// branch and returns the empty target link separately, whereas this build merges both return paths
// into one epilogue and keeps this and the actor in the opposite callee-saved registers. The calls,
// branches and values are identical.
ksys::act::BaseProcLink& GanonThrowTornado::getTornadoPartsActor(s32) const {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (!enemy)
        return uking::ai::sEmptyTargetLink;
    return ksys::act::getActorPartsActor(enemy->getPartsActorList(), mThrowPartsName_d);
}

const sead::Vector3f* GanonThrowTornado::getTornadoSpawnOffset(s32) const {
    return mAppearOffset_s;
}

bool GanonThrowTornado::isFinished() const {
    return isFinishedAS(0, 0);
}

}  // namespace uking::action
