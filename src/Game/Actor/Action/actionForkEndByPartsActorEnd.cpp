#include "Game/Actor/Action/actionForkEndByPartsActorEnd.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::action {

ForkEndByPartsActorEnd::ForkEndByPartsActorEnd(const InitArg& arg) : Fork(arg) {}

ForkEndByPartsActorEnd::~ForkEndByPartsActorEnd() {
    // The string's destructor is trivial, but the original still resets the object's vtable
    // pointer before destroying the member, so the member is destroyed explicitly.
    mPartsKey_s.~SafeStringBase<char>();
}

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
