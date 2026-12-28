#include "Game/Actor/Action/actionGiantCatchTreeWeapon.h"

#include "Game/Actor/actGiantArmIk.h"
#include "Game/Actor/actGiantEnemy.h"

namespace uking::action {

GiantCatchTreeWeapon::GiantCatchTreeWeapon(const InitArg& arg) : Catch(arg) {}

GiantCatchTreeWeapon::~GiantCatchTreeWeapon() = default;

bool GiantCatchTreeWeapon::init_(sead::Heap* heap) {
    return Catch::init_(heap);
}

void GiantCatchTreeWeapon::enter_(ksys::act::ai::InlineParamPack* params) {
    Catch::enter_(params);
}

void GiantCatchTreeWeapon::leave_() {
    if (auto* giant = sead::DynamicCast<act::GiantEnemy>(mActor)) {
        if (auto* arms = sead::DynamicCast<act::GiantArmIk>(giant->getArmIk()))
            arms->clearRightArmFlags();
    }
    Catch::leave_();
}

void GiantCatchTreeWeapon::loadParams_() {
    Catch::loadParams_();
    getStaticParam(&mCatchPosOffset_s, "CatchPosOffset");
}

void GiantCatchTreeWeapon::calc_() {
    Catch::calc_();
}

}  // namespace uking::action
