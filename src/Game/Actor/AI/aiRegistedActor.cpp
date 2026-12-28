#include "Game/Actor/AI/aiRegistedActor.h"

#include <algorithm>
#include <container/seadBuffer.h>
#include <prim/seadContainerIterator.h>
#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/AI/aiRegistedActorUnit.h"
#include "Game/Actor/actAITreeVariableBase.h"

namespace uking::ai {

RegistedActor::RegistedActor(const InitArg& arg) : ksys::act::ai::Ai(arg) {}

RegistedActor::~RegistedActor() = default;

bool RegistedActor::init_(sead::Heap* heap) {
    return ksys::act::ai::Ai::init_(heap);
}

void RegistedActor::enter_(ksys::act::ai::InlineParamPack* params) {
    auto* base = *static_cast<AITreeVariableBase**>(mRegistedActorUnit_a);
    const auto* unit = sead::DynamicCast<RegistedActorUnit>(base);

    s32 num = 0;
    if (unit) {
        const auto& links = unit->mRegistedActorSet.mLinks;
        constexpr s32 num_links = sizeof(links) / sizeof(links[0]);
        const sead::Buffer<const uking::act::RegistedActorEntry> entries(num_links, &links[0]);
        const auto range = sead::stdIterator(entries);
        num = std::count_if(range.begin(), range.end(),
                            [](const auto& entry) { return entry.link.hasProcInCalcState(); });
    }
    changeToActionByNum(num, params);
}

// Selection only happens on entry. Ai::calc() runs the selected child.
void RegistedActor::calc_() {}

void RegistedActor::leave_() {
    ksys::act::ai::Ai::leave_();
}

void RegistedActor::changeToActionByNum(s32 num, ksys::act::ai::InlineParamPack* params) {}

void RegistedActor::loadParams_() {
    getAITreeVariable(&mRegistedActorUnit_a, "RegistedActorUnit");
}

bool RegistedActor::isFailed() const {
    return getCurrentChild()->isFailed() || ksys::act::ai::Ai::isFailed();
}

bool RegistedActor::isFinished() const {
    return getCurrentChild()->isFinished() || ksys::act::ai::Ai::isFinished();
}

}  // namespace uking::ai
