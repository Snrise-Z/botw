#pragma once

#include "KingSystem/Event/evtActionBase.h"
#include "KingSystem/Utils/Types.h"

namespace evfl {
class ParamAccessor;
}

namespace uking::event {

/// An action that belongs to an event actor.
class Action : public ksys::evt::ActionBase {
    SEAD_RTTI_OVERRIDE(Action, ksys::evt::ActionBase)
public:
    // NOTE: the constructor and destructor are only declared here (part 1); they are defined
    // as part of part 2, so the class currently has no complete vtable.
    Action(const evfl::ResAction* action, ksys::evt::ActorBase* parent);
    ~Action() override;

    void setupParams(ksys::evt::ActionContext& context, const evfl::ParamAccessor& params) override;

private:
    u32 _71c = 0;
};
KSYS_CHECK_SIZE_NX150(Action, 0x720);

}  // namespace uking::event
