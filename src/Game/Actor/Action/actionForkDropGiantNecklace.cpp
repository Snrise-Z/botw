#include "Game/Actor/Action/actionForkDropGiantNecklace.h"
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actGiantNecklaceUnit.h"

namespace uking::action {

ForkDropGiantNecklace::ForkDropGiantNecklace(const InitArg& arg) : ksys::act::ai::Action(arg) {}

ForkDropGiantNecklace::~ForkDropGiantNecklace() = default;

bool ForkDropGiantNecklace::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void ForkDropGiantNecklace::enter_(ksys::act::ai::InlineParamPack* params) {
    mFlags.set(Flag::Changeable);

    auto* slot = static_cast<void* const*>(mGiantNecklaceUnit_a);
    auto* base = static_cast<AITreeVariableBase*>(*slot);
    if (auto* necklace = sead::DynamicCast<act::GiantNecklaceUnit>(base)) {
        for (u32 i = 0; i < u32(necklace->mParts.size()); ++i)
            necklace->drop(i);
    }
}

void ForkDropGiantNecklace::leave_() {
    ksys::act::ai::Action::leave_();
}

void ForkDropGiantNecklace::loadParams_() {
    getAITreeVariable(&mGiantNecklaceUnit_a, "GiantNecklaceUnit");
}

void ForkDropGiantNecklace::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
