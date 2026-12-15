#include "Game/Actor/Action/actionForkInWaterDropWeaponWithSpeed.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkInWaterDropWeaponWithSpeed::ForkInWaterDropWeaponWithSpeed(const InitArg& arg)
    : ForkDropWeapon(arg) {}

ForkInWaterDropWeaponWithSpeed::~ForkInWaterDropWeaponWithSpeed() = default;

bool ForkInWaterDropWeaponWithSpeed::init_(sead::Heap* heap) {
    return ForkDropWeapon::init_(heap);
}

void ForkInWaterDropWeaponWithSpeed::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkDropWeapon::enter_(params);
    mHasDropped = false;
}

void ForkInWaterDropWeaponWithSpeed::leave_() {
    ForkDropWeapon::leave_();
}

void ForkInWaterDropWeaponWithSpeed::loadParams_() {
    ForkDropWeapon::loadParams_();
    getStaticParam(&mInWaterDepth_s, "InWaterDepth");
    getStaticParam(&mOutWaterDepth_s, "OutWaterDepth");
}

void ForkInWaterDropWeaponWithSpeed::calc_() {
    ForkDropWeapon::calc_();

    f32 depth;
    if (mActor->getInWater()) {
        const f32 mtx_y = mActor->getMtx().getTranslation().y;
        depth = mActor->getWaterSurfaceY() - mtx_y;
    } else {
        depth = 0.0f;
    }

    if (depth > *mInWaterDepth_s) {
        if (!mHasDropped)
            dropWeapon();
        mHasDropped = true;
    } else if (depth <= *mOutWaterDepth_s) {
        mHasDropped = false;
    }
}

}  // namespace uking::action
