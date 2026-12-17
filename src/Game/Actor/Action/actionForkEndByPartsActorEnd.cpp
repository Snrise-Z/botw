#include "Game/Actor/Action/actionForkEndByPartsActorEnd.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

ForkEndByPartsActorEnd::ForkEndByPartsActorEnd(const InitArg& arg) : Fork(arg) {}

// NON_MATCHING: the original resets the object's vtable pointer before destroying the base class
// while ours leaves that to the base destructor; the destruction itself is identical.
ForkEndByPartsActorEnd::~ForkEndByPartsActorEnd() = default;

bool ForkEndByPartsActorEnd::init_(sead::Heap* heap) {
    return Fork::init_(heap);
}

void ForkEndByPartsActorEnd::enter_(ksys::act::ai::InlineParamPack* params) {
    Fork::enter_(params);

    if (!getActor()->getPartsActorList())
        setFailed();
}

void ForkEndByPartsActorEnd::leave_() {
    Fork::leave_();
}

void ForkEndByPartsActorEnd::loadParams_() {
    Fork::loadParams_();
    getStaticParam(&mPartsKey_s, "PartsKey");
}

void ForkEndByPartsActorEnd::calc_() {
    Fork::calc_();

    auto* parts = getActor()->getPartsActorList();
    if (!parts) {
        setFailed();
        return;
    }

    if (ksys::act::getActorPartsActor(parts, mPartsKey_s).hasProcInCalcState())
        return;

    setEndState();
}

}  // namespace uking::action
