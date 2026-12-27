#include "Game/Actor/Horse/Action/actionHorseReinsDefaultAction.h"

#include "KingSystem/ActorSystem/actActor.h"

namespace uking::action {

HorseReinsDefaultAction::HorseReinsDefaultAction(const InitArg& arg) : ksys::act::ai::Action(arg) {}

void HorseReinsDefaultAction::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void HorseReinsDefaultAction::leave_() {
    mActor->clearModelBindInfo(&mBoneActorBind);
    for (u32 i = 0; i < 20; ++i)
        mBoneActorBind.getEntry(i).reset();
}

void HorseReinsDefaultAction::loadParams_() {}

void HorseReinsDefaultAction::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
