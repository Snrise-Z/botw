#include "KingSystem/Sound/Actor/Action/actionPlayerEmitEquipmentNoise.h"

#include "KingSystem/Sound/sndEquipNoiseMgr.h"

namespace ksys::snd {

PlayerEmitEquipmentNoise::PlayerEmitEquipmentNoise(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

PlayerEmitEquipmentNoise::~PlayerEmitEquipmentNoise() = default;

bool PlayerEmitEquipmentNoise::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

// NON_MATCHING: Clang uses a different stack slot for the speed level passed by reference.
bool PlayerEmitEquipmentNoise::oneShot_() {
    s32 speed_level = 1;
    f32 intensity = 0.05f;
    if (mSpeed_d == "Dash") {
        speed_level = 3;
        intensity = 0.3f;
    } else if (mSpeed_d == "Fast") {
        speed_level = 2;
        intensity = 0.2f;
    } else if (mSpeed_d == "MdlSpd") {
        speed_level = 2;
        intensity = 0.15f;
    }

    if (mSteppingFoot_d == "Right")
        EquipNoiseMgr::instance()->emitRightFootNoise(intensity);
    else if (mSteppingFoot_d == "Left")
        EquipNoiseMgr::instance()->emitLeftFootNoise(intensity);
    else
        EquipNoiseMgr::instance()->emitEquipmentNoise(speed_level);
    return true;
}

void PlayerEmitEquipmentNoise::loadParams_() {
    getDynamicParam(&mSteppingFoot_d, "SteppingFoot");
    getDynamicParam(&mSpeed_d, "Speed");
}

}  // namespace ksys::snd
