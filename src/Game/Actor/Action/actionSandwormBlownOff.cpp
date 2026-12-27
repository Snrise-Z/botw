#include "Game/Actor/Action/actionSandwormBlownOff.h"

#include "Game/Actor/actSandworm.h"
#include "Game/Actor/actVacuumShoot.h"

namespace uking::action {

SandwormBlownOff::SandwormBlownOff(const InitArg& arg) : ksys::act::ai::Action(arg) {}

SandwormBlownOff::~SandwormBlownOff() = default;

bool SandwormBlownOff::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void SandwormBlownOff::enter_(ksys::act::ai::InlineParamPack*) {
    const auto* life = mActor->getLife();
    mInitialLife = life ? *life : 1;
    mTimer.reset(*mTimer_s);
    if (auto* worm = sead::DynamicCast<act::Sandworm>(mActor)) {
        worm->setTargetModelOffsetY(*mTargetSandOffset_s);
        worm->setTargetVerticalSpeed(*mSandOffsetSpeed_s);
    }
    playAS(mASName_s.cstr(), false, 0, 0, -1.0f);
    mFirstFrame = true;
    if (auto* model = mActor->getModel()) {
        mSpine4.search(model, "Spine_4");
        mSpine8.search(model, "Spine_8");
    }
    mBlowOffFrames = 0.0f;
}

bool SandwormBlownOff::isBlowOffPathClear(sead::Vector3f* start, sead::Vector3f* spine4,
                                          sead::Vector3f* spine8) {
    const auto blocked = [](sead::Vector3f* from, sead::Vector3f* to) {
        return act::rayCastSimple(from, to, nullptr, nullptr, nullptr, 0.5f);
    };
    const auto blocked_below = [&](sead::Vector3f* pos) {
        auto below = *pos;
        below.y -= 6.0f;
        return blocked(pos, &below);
    };
    return !blocked(start, spine4) && !blocked_below(spine4) && !blocked(spine4, spine8) &&
           !blocked_below(spine8);
}

void SandwormBlownOff::leave_() {
    mSpine4.getKey().reset();
    mSpine8.getKey().reset();
    if (auto* worm = sead::DynamicCast<act::Sandworm>(mActor))
        worm->setTargetPitch(0.0f);
}

void SandwormBlownOff::loadParams_() {
    getStaticParam(&mLimitDamage_s, "LimitDamage");
    getStaticParam(&mSandOffsetSpeed_s, "SandOffsetSpeed");
    getStaticParam(&mTargetSandOffset_s, "TargetSandOffset");
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mASName_s, "ASName");
    getStaticParam(&mDamageASName_s, "DamageASName");
    getStaticParam(&mSmallDamageASName_s, "SmallDamageASName");
    getStaticParam(&mDamageRigidName_s, "DamageRigidName");
}

void SandwormBlownOff::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
