#include "Game/Actor/Action/actionOctarockReloadWig.h"

#include "Game/Actor/actOctarockFormChangeUnit.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

OctarockReloadWig::OctarockReloadWig(const InitArg& arg) : IgniteActorReloadBase(arg) {}

OctarockReloadWig::~OctarockReloadWig() = default;

bool OctarockReloadWig::init_(sead::Heap* heap) {
    return IgniteActorReloadBase::init_(heap);
}

void OctarockReloadWig::enter_(ksys::act::ai::InlineParamPack* params) {
    mIsHideStateUpdated = false;
    IgniteActorReloadBase::enter_(params);
}

void OctarockReloadWig::leave_() {
    if (!mIsHideStateUpdated && mController.getActor()->getConnectedCalcChild()) {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mOctarockFormChangeUnit_a);
        if (auto* unit = sead::DynamicCast<uking::act::OctarockFormChangeUnit>(base))
            uking::act::aiOctarockUpdateHideState(unit);
        mIsHideStateUpdated = true;
    }

    IgniteActorReloadBase::leave_();
}

void OctarockReloadWig::loadParams_() {
    IgniteActorReloadBase::loadParams_();
    mController.mActorPartsName = "Wig";
    getAITreeVariable(&mOctarockFormChangeUnit_a, "OctarockFormChangeUnit");
}

void OctarockReloadWig::calc_() {
    IgniteActorReloadBase::calc_();

    if (!mIsHideStateUpdated && mController.getActor()->getConnectedCalcChild()) {
        auto* base = *static_cast<uking::AITreeVariableBase**>(mOctarockFormChangeUnit_a);
        if (auto* unit = sead::DynamicCast<uking::act::OctarockFormChangeUnit>(base))
            uking::act::aiOctarockUpdateHideState(unit);
        mIsHideStateUpdated = true;
    }
}

}  // namespace uking::action
