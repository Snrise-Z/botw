#include "Game/Actor/AI/aiPartsSleepSelect.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai {

PartsSleepSelect::PartsSleepSelect(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

// Keep the destructor out of line so the compiler emits the class's vtable update.
PartsSleepSelect::~PartsSleepSelect() {
    asm volatile("" ::: "memory");
}

bool PartsSleepSelect::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void PartsSleepSelect::enter_(ksys::act::ai::InlineParamPack* params) {
    if (isPartsActorSleeping())
        changeChild("寝てる", params);
    else
        changeChild("起きてる", params);
}

void PartsSleepSelect::calc_() {
    if (!getCurrentChild()->isChangeable())
        return;

    const bool is_asleep_child = isCurrentChild("寝てる");
    const bool is_asleep = isPartsActorSleeping();
    if (is_asleep_child) {
        if (!is_asleep)
            changeChild("起きてる");
    } else if (is_asleep) {
        changeChild("寝てる");
    }
}

void PartsSleepSelect::leave_() {
    ksys::act::ai::Ai::leave_();
}

// NON_MATCHING: pure codegen difference (the zero-initialising stores of the local variables are
// scheduled in a different order); the instructions are otherwise identical.
bool PartsSleepSelect::isPartsActorSleeping() {
    auto* enemy = sead::DynamicCast<uking::act::Enemy>(mActor);
    if (enemy == nullptr)
        return false;

    const sead::SafeString& parts_name = mPartsName_s;
    ksys::act::ActorLinkConstDataAccess accessor;
    auto& parts = ksys::act::getActorPartsActor(enemy->getPartsActorList(), parts_name);
    ksys::act::acquireActor(&parts, &accessor);
    if (!accessor.hasProc())
        return true;
    return accessor.isStateSleep();
}

bool PartsSleepSelect::isFailed() const {
    return getCurrentChild()->isFailed();
}

bool PartsSleepSelect::isFinished() const {
    return getCurrentChild()->isFinished();
}

void PartsSleepSelect::loadParams_() {
    getStaticParam(&mPartsName_s, "PartsName");
}

}  // namespace uking::ai
