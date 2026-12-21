#pragma once

#include "Game/Actor/Action/actionStepDoubleAttack.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DoubleAttack : public StepDoubleAttack {
    SEAD_RTTI_OVERRIDE(DoubleAttack, StepDoubleAttack)
public:
    explicit DoubleAttack(const InitArg& arg);

    // Declared before the destructor so that enter_ is the class's key function; this keeps the
    // vtable and RTTI in this translation unit, like the original. The destructor is defined next
    // to StepDoubleAttack's so the base destructor can be inlined into it.
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    ~DoubleAttack() override;

protected:
};

}  // namespace uking::action
