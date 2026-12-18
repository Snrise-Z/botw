#include "Game/Actor/Action/actionInsectLevelFlyMove.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actChemical.h"
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace uking::action {

InsectLevelFlyMove::InsectLevelFlyMove(const InitArg& arg) : LevelFlyMove(arg) {}

// NON_MATCHING: the compiler elides the store of this class's own vtable pointer before the base
// destructor runs, so the deleting destructor is 48 bytes shorter; the destruction itself is
// identical.
InsectLevelFlyMove::~InsectLevelFlyMove() = default;

bool InsectLevelFlyMove::init_(sead::Heap* heap) {
    return LevelFlyMove::init_(heap);
}

void InsectLevelFlyMove::enter_(ksys::act::ai::InlineParamPack* params) {
    LevelFlyMove::enter_(params);

    mSpeedFactor.value = 1.0f;
    mSpeedFactor.prev_value = 1.0f;
}

void InsectLevelFlyMove::leave_() {
    LevelFlyMove::leave_();
}

void InsectLevelFlyMove::loadParams_() {
    LevelFlyMove::loadParams_();
    getStaticParam(&mReduceSpeedRateWithWind_s, "ReduceSpeedRateWithWind");
    getStaticParam(&mWindVelocityLimit4Reduce_s, "WindVelocityLimit4Reduce");
}

// NON_MATCHING: instruction scheduling. Our build hoists the load of the wind velocity's Z
// component to the top of the vector length computation; the control flow, calls and result are
// identical.
void InsectLevelFlyMove::calc_() {
    LevelFlyMove::calc_();

    if (*mReduceSpeedRateWithWind_s < 1.0f) {
        auto* cc = mActor->getCharacterController();
        if (cc) {
            auto* chemical = mActor->getChemicalStuff();
            if (chemical) {
                const f32 wind_limit =
                    *mWindVelocityLimit4Reduce_s > 0.0f ? *mWindVelocityLimit4Reduce_s : 0.01f;

                // Actors that do not react to wind use the zero vector instead of the wind
                // velocity.
                sead::Vector3f wind =
                    (chemical->mFlags & 0x1000000) ? sead::Vector3f::zero : chemical->mWindVelocity;

                f32 wind_speed = wind.length();
                wind_speed = sead::Mathf::clamp(wind_speed, 0.0f, wind_limit);

                const f32 reduce_rate = *mReduceSpeedRateWithWind_s;
                const f32 factor = 1.0f + (wind_speed / wind_limit) * (reduce_rate - 1.0f);
                mSpeedFactor.lerp(factor, 0.22f);

                sead::Vector3f velocity;
                cc->getVelocity(&velocity);
                velocity *= mSpeedFactor.value;
                cc->setVelocity(velocity);
            }
        }
    }
}

}  // namespace uking::action
