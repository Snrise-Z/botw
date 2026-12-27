#include "Game/Actor/Action/actionForkSetSwarmMaterialAnimByDist.h"

#include <algorithm>

#include "Game/Actor/actSwarm.h"
#include "Game/Actor/actSwarmUnitBase.h"
#include "KingSystem/System/VFR.h"

namespace uking::action {

ForkSetSwarmMaterialAnimByDist::ForkSetSwarmMaterialAnimByDist(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkSetSwarmMaterialAnimByDist::~ForkSetSwarmMaterialAnimByDist() = default;

bool ForkSetSwarmMaterialAnimByDist::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkSetSwarmMaterialAnimByDist::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);
}

void ForkSetSwarmMaterialAnimByDist::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkSetSwarmMaterialAnimByDist::loadParams_() {
    getStaticParam(&mApplyMaterialAnimNumPerFrame_s, "ApplyMaterialAnimNumPerFrame");
    getStaticParam(&mSetState_s, "SetState");
    getStaticParam(&mApplyMaterialAnimDist_s, "ApplyMaterialAnimDist");
    getStaticParam(&mMaterialAnimFrame_s, "MaterialAnimFrame");
    getStaticParam(&mMaterialAnimName_s, "MaterialAnimName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkSetSwarmMaterialAnimByDist::calc_() {
    updateSwarmMaterialAnim();
}

void ForkSetSwarmMaterialAnimByDist::updateSwarmMaterialAnim() {
    if (mMaterialAnimName_s.isEmpty())
        return;

    auto* swarm = static_cast<act::Swarm*>(mActor);
    const auto& target = *mTargetPos_d;
    const auto offset = swarm->getMtx().getTranslation() - target;
    const s32 state = *mSetState_s;
    const f32 distance = offset.length();
    // SetState reverses the test for the swarm center, not the test for individual units.
    if (state == 0) {
        if (distance >= *mApplyMaterialAnimDist_s)
            return;
    } else if (distance <= *mApplyMaterialAnimDist_s) {
        return;
    }

    const s32 num_units = swarm->mUnits.size();
    s32 remaining =
        std::max(1, s32(*mApplyMaterialAnimNumPerFrame_s * ksys::VFR::instance()->getDeltaFrame()));
    for (s32 i = 0; i < num_units; ++i) {
        auto* unit = swarm->mUnits[i];
        if (!unit)
            continue;
        if ((unit->mLocalMtx.getTranslation() - target).length() <= *mApplyMaterialAnimDist_s &&
            unit->setMaterialAnim(*mMaterialAnimFrame_s, mMaterialAnimName_s)) {
            if (--remaining <= 0)
                break;
        }
    }
}

}  // namespace uking::action
