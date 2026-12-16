#include "Game/Actor/Action/actionForkAlwaysSetModelEffect.h"
#include "KingSystem/ActorSystem/AS/ASList.h"
#include "KingSystem/ActorSystem/AS/asSequence.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Physics/System/physInstanceSet.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

ForkAlwaysSetModelEffect::ForkAlwaysSetModelEffect(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

ForkAlwaysSetModelEffect::~ForkAlwaysSetModelEffect() = default;

bool ForkAlwaysSetModelEffect::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkAlwaysSetModelEffect::enter_(ksys::act::ai::InlineParamPack* params) {
    mTimer = 0.0f;

    if (auto* as_list = getActor()->getASList())
        as_list->invokeSequenceFunction(0, 0, &ksys::as::Sequence::setModelEffectAmount, 0.0f);

    if (auto* physics = getActor()->getPhysics())
        physics->enableModelEffect();
}

void ForkAlwaysSetModelEffect::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkAlwaysSetModelEffect::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
}

// NON_MATCHING: the timer division operands are allocated in the opposite order.
void ForkAlwaysSetModelEffect::calc_() {
    ksys::Timer::update(&mTimer, 1.0f);

    const f32 value = sead::Mathf::clamp(mTimer * (1.0f / static_cast<f32>(*mTimer_s)), 0.0f, 1.0f);
    getActor()->setModelEffectAmount(value);

    if (mTimer >= static_cast<f32>(*mTimer_s))
        setFinished();
}

}  // namespace uking::action
