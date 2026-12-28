#include "Game/Actor/AI/aiPriestBossMeta.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actPriestBossMetaAIUnit.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

namespace {

uking::act::PriestBossMetaAIUnit* resolveMetaAIUnit(const void* slot) {
    return sead::DynamicCast<uking::act::PriestBossMetaAIUnit>(
        *static_cast<uking::AITreeVariableBase* const*>(slot));
}

}  // namespace

PriestBossMeta::PriestBossMeta(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

PriestBossMeta::~PriestBossMeta() = default;

uking::act::PriestBossMetaAIUnit* PriestBossMeta::getPriestBossMetaAIUnit() {
    return resolveMetaAIUnit(mPriestBossMetaAIUnit_a);
}

bool PriestBossMeta::acquireEntryActor(s32 index,
                                       ksys::act::ActorLinkConstDataAccess* accessor) const {
    return resolveMetaAIUnit(mPriestBossMetaAIUnit_a)->acquireEntryActor(index, accessor);
}

bool PriestBossMeta::acquireEntryActorLink(s32 index, ksys::act::BaseProcLink* link) const {
    ksys::act::ActorLinkConstDataAccess accessor;
    if (acquireEntryActor(index, &accessor))
        accessor.linkAcquire(link);
    return link->hasProc();
}

bool PriestBossMeta::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PriestBossMeta::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Ai::enter_(params);
}

void PriestBossMeta::calc_() {}

void PriestBossMeta::leave_() {
    ksys::act::ai::Ai::leave_();
}

void PriestBossMeta::loadParams_() {
    getAITreeVariable(&mMetaAILife_a, "MetaAILife");
    getAITreeVariable(&mMetaAIMaxLife_a, "MetaAIMaxLife");
    getAITreeVariable(&mPriestBossMetaAIUnit_a, "PriestBossMetaAIUnit");
}

}  // namespace uking::ai
