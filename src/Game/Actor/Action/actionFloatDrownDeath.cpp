#include "Game/Actor/Action/actionFloatDrownDeath.h"

#include <math/seadVector.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

FloatDrownDeath::FloatDrownDeath(const InitArg& arg) : ksys::act::ai::Action(arg) {}

FloatDrownDeath::~FloatDrownDeath() = default;

bool FloatDrownDeath::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void FloatDrownDeath::enter_(ksys::act::ai::InlineParamPack* params) {
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);

    ai::dropAllWeapons(mActor, &sead::Vector3f::zero, true, false, nullptr, false);

    if (auto* cc = mActor->getCharacterController())
        mCCAccessor.changeMotionType(cc, ksys::act::MotionType::Hover);
}

void FloatDrownDeath::leave_() {
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(mActor));
}

void FloatDrownDeath::loadParams_() {
    getStaticParam(&mFloatDepth_s, "FloatDepth");
    getStaticParam(&mFloatSpeed_s, "FloatSpeed");
    getStaticParam(&mASName_s, "ASName");
}

void FloatDrownDeath::calc_() {
    if (auto* cc = mActor->getCharacterController()) {
        sead::Vector3f velocity;
        cc->getVelocity(&velocity);

        ksys::VFR::multiply(&velocity.x, 0.65f);

        f32 vertical_speed = velocity.y / 30.0f;

        f32 depth = 0.0f;
        if (mActor->getInWater()) {
            const f32 pos_y = mActor->getMtx().getTranslation().y;
            const f32 surface_y = mActor->getWaterSurfaceY();
            depth = surface_y - pos_y;
        }

        ai::calcFloatVerticalSpeed(vertical_speed, depth, *mFloatDepth_s, 0.0f, 0.1f, 30.0f,
                                   *mFloatSpeed_s, &vertical_speed);
        velocity.y = vertical_speed * 30.0f;

        ksys::VFR::multiply(&velocity.z, 0.65f);

        cc->setVelocity(velocity);
        uking::act::dampCharacterControllerAngularVelocity(cc, 0.85f);
    }

    if (isFinishedAS(0, 0))
        setFinished();
}

}  // namespace uking::action
