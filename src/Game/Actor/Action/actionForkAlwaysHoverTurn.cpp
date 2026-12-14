#include "Game/Actor/Action/actionForkAlwaysHoverTurn.h"
#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

ForkAlwaysHoverTurn::ForkAlwaysHoverTurn(const InitArg& arg) : ForkAlwaysTurn(arg) {}

ForkAlwaysHoverTurn::~ForkAlwaysHoverTurn() = default;

bool ForkAlwaysHoverTurn::init_(sead::Heap* heap) {
    return ForkAlwaysTurn::init_(heap);
}

void ForkAlwaysHoverTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    ForkAlwaysTurn::enter_(params);
    mCCAccessor.changeMotionType(mCCAccessor.getCharacterController(getActor()),
                                 ksys::act::MotionType::Hover);
}

void ForkAlwaysHoverTurn::leave_() {
    ForkAlwaysTurn::leave_();
    auto* actor = getActor();
    mCCAccessor.resetRigidBodyMotion(actor);
    mCCAccessor.resetMotionType(mCCAccessor.getCharacterController(actor));
}

void ForkAlwaysHoverTurn::loadParams_() {
    ForkAlwaysTurn::loadParams_();
}

void ForkAlwaysHoverTurn::calc_() {
    ForkAlwaysTurn::calc_();
}

void ForkAlwaysHoverTurn::applyPosReduceRatio(f32 ratio) {
    uking::act::dampLinearVelocity(getActor(), ratio);
}

}  // namespace uking::action
