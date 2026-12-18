#include "Game/Actor/Action/actionPriestBossCloneFastWarp.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"

namespace uking::action {

PriestBossCloneFastWarp::PriestBossCloneFastWarp(const InitArg& arg) : ksys::act::ai::Action(arg) {}

PriestBossCloneFastWarp::~PriestBossCloneFastWarp() = default;

bool PriestBossCloneFastWarp::acquireEntryActor(s32 index,
                                                ksys::act::ActorLinkConstDataAccess* accessor) {
    auto* unit = sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
        *static_cast<uking::AITreeVariableBase**>(mPriestBossMetaAIUnit_a));
    return unit->acquireEntryActor(index, accessor);
}

bool PriestBossCloneFastWarp::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void PriestBossCloneFastWarp::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void PriestBossCloneFastWarp::leave_() {
    ksys::act::ai::Action::leave_();
}

void PriestBossCloneFastWarp::loadParams_() {
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

void PriestBossCloneFastWarp::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
