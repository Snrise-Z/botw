#pragma once

#include <basis/seadTypes.h>
#include <evfl/Action.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/Utils/Types.h"

namespace evfl {
struct ResAction;
}

namespace ksys::evt {

class ActorBase;
class ActionContext;

/// Base class for the actions that belong to an event actor.
class ActionBase {
    SEAD_RTTI_BASE(ActionBase)

public:
    ActionBase(const evfl::ResAction* action, ActorBase* parent);
    virtual ~ActionBase();

    const evfl::ResAction* getResAction() const { return mResAction; }

    ActorBase* getParent() const { return mParent; }

    virtual void invokeFlowchart(evfl::ActionDoneHandler& handler, const evfl::ActionArg& arg,
                                 evfl::ActionDoneHandler& source);
    virtual void onClipEnter(ActionContext* context, const evfl::ActionArg& arg);
    virtual void onClipLeave(ActionContext* context, const evfl::ActionArg& arg);
    virtual void setupParams(ActionContext& context, const evfl::ParamAccessor& params) {}
    virtual void play();

    bool isFinished() const;

private:
    struct ActionSlot {
        evfl::ActionDoneHandler handler;
        ActionContext* context;
    };
    KSYS_CHECK_SIZE_NX150(ActionSlot, 0x38);

    ActorBase* mParent;                 // 0x08
    ActionSlot mSlots[32];              // 0x10
    const evfl::ResAction* mResAction;  // 0x710
    s32 mFramesSinceRequest = 0;        // 0x718
};
KSYS_CHECK_SIZE_NX150(ActionBase, 0x720);

}  // namespace ksys::evt
