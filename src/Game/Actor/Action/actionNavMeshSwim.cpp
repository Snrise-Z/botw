#include "Game/Actor/Action/actionNavMeshSwim.h"

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

NavMeshSwim::NavMeshSwim(const InitArg& arg) : NavMeshMoveBase(arg) {}

NavMeshSwim::~NavMeshSwim() = default;

bool NavMeshSwim::init_(sead::Heap* heap) {
    return NavMeshMoveBase::init_(heap);
}

void NavMeshSwim::enter_(ksys::act::ai::InlineParamPack* params) {
    NavMeshMoveBase::enter_(params);
    mCCAccessor.changeMotionType(mActor->getCharacterController(), ksys::act::MotionType::Hover);
}

void NavMeshSwim::leave_() {
    mCCAccessor.resetMotionType(mActor->getCharacterController());
    NavMeshMoveBase::leave_();
}

void NavMeshSwim::loadParams_() {
    NavMeshMoveBase::loadParams_();
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mASName_s, "ASName");
}

void NavMeshSwim::calc_() {
    NavMeshMoveBase::calc_();
}

void NavMeshSwim::playMoveAS() {
    if (mASName_s.isEmpty())
        return;

    playAS(mASName_s.cstr(), true, 0, 0, -1.0);
}

// NON_MATCHING: pure codegen; the parameters are saved in the opposite order and the result
// vector is written with a different instruction schedule. Every value, call and branch is
// identical.
void NavMeshSwim::applyMoveVelocity(ksys::phys::CharacterController* cc, const sead::Vector3f& dir,
                                    f32 speed) {
    sead::Vector3f velocity;
    cc->getLinearVelocity(&velocity);

    const f32 velocity_y = velocity.y / 30.0f;

    f32 depth = 0.0f;
    if (mActor->getInWater()) {
        const f32 pos_y = mActor->getMtx().getTranslation().y;
        const f32 surface_y = mActor->getWaterSurfaceY();
        depth = surface_y - pos_y;
    }

    f32 vertical_speed;
    uking::ai::calcFloatVerticalSpeed(velocity_y, depth, *mFloatDepth_s, *mInWaterDepth_s, 0.1f,
                                      30.0f, -1.0f, &vertical_speed);

    velocity = dir * speed;
    velocity.y += vertical_speed;
    uking::act::setCharacterControllerFrameVelocity(cc, velocity);
}

}  // namespace uking::action
