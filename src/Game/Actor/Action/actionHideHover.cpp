#include "Game/Actor/Action/actionHideHover.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actLodState.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/XLink/xlinkSearchAndEmit.h"

namespace uking::action {

HideHover::HideHover(const InitArg& arg) : ksys::act::ai::Action(arg) {}

HideHover::~HideHover() = default;

bool HideHover::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void HideHover::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);

    auto* actor = getActor();
    uking::act::disableActorPhysicsAndTargeting(actor, &mPhysicsState, *mIsKeepLifeGage_s,
                                                mEffectName_s.isEmpty());

    if (auto* lod = actor->getLodState())
        lod->getFlags26().setBit(0);

    mTimer = *mTimer_s;
    mSkipEffectEmit = true;
    mEffectEmitted = false;
    if (*mIsChangeable_s)
        mFlags.set(Flag::Changeable);
}

void HideHover::leave_() {
    mEffect.fadeXLink();

    auto* actor = getActor();
    if (auto* lod = actor->getLodState())
        lod->getFlags26().resetBit(0);

    uking::act::restoreActorPhysicsAndTargeting(actor, &mPhysicsState, *mIsKeepLifeGage_s);
}

void HideHover::loadParams_() {
    getStaticParam(&mTimer_s, "Timer");
    getStaticParam(&mEffectName_s, "EffectName");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsKeepLifeGage_s, "IsKeepLifeGage");
}

void HideHover::calc_() {
    if (mSkipEffectEmit) {
        mSkipEffectEmit = false;
    } else if (!mEffectEmitted) {
        mEffectEmitted = true;
        if (!mEffectName_s.isEmpty()) {
            ksys::xlink::xlinkSearchAndEmit(getActor(), mEffectName_s.cstr(),
                                            ksys::xlink::SearchType::Both, &mEffect);
        }
    }

    ksys::Timer::update(&mTimer, -1.0f);
    if (mTimer <= 0.0f)
        setFinished();
}

}  // namespace uking::action
