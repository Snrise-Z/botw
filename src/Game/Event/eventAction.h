#pragma once

#include "KingSystem/Event/evtActionBase.h"
#include "KingSystem/Utils/Types.h"

namespace evfl {
class ActionDoneHandler;
struct ActionArg;
class ParamAccessor;
}  // namespace evfl

namespace ksys::evt {
class ActionContext;
}

namespace uking::event {

/// An action that belongs to an event actor.
class Action : public ksys::evt::ActionBase {
    SEAD_RTTI_OVERRIDE(Action, ksys::evt::ActionBase)
public:
    Action(const evfl::ResAction* action, ksys::evt::ActorBase* parent);
    ~Action() override;

    void invokeFlowchart(evfl::ActionDoneHandler& handler, const evfl::ActionArg& arg,
                         evfl::ActionDoneHandler& source) override;
    void onClipEnter(ksys::evt::ActionContext* context, const evfl::ActionArg& arg) override;
    void onClipLeave(ksys::evt::ActionContext* context, const evfl::ActionArg& arg) override;

    void setupParams(ksys::evt::ActionContext& context, const evfl::ParamAccessor& params) override;

private:
    void handleDemoActionName(ksys::evt::ActionContext* context, const evfl::ActionArg& arg);

    /// Initialised to zero by the constructor; never read by the decompiled code.
    u32 mFlags = 0;  // 0x71c
};
KSYS_CHECK_SIZE_NX150(Action, 0x720);

}  // namespace uking::event
