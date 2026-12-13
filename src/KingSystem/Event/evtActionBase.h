#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace evfl {
struct ResAction;
class ParamAccessor;
}  // namespace evfl

namespace ksys::evt {

class ActorBase;
class ActionContext;

/// Base class for the actions that belong to an event actor.
///
/// Only the parts that are needed by ActorBase are modelled so far.
class ActionBase {
    SEAD_RTTI_BASE(ActionBase)

public:
    ActionBase(const evfl::ResAction* action, ActorBase* parent);
    virtual ~ActionBase();

    const evfl::ResAction* getResAction() const { return mResAction; }

    ActorBase* getParent() const { return mParent; }

    virtual bool m4();
    virtual void m5(bool, bool);
    virtual bool m6();
    virtual void setupParams(ActionContext& context, const evfl::ParamAccessor& params) {}
    virtual void play();

private:
    ActorBase* mParent;                 // 0x08
    u8 _10[0x710 - 0x10];               // 0x10
    const evfl::ResAction* mResAction;  // 0x710
    u32 _718 = 0;                       // 0x718
};

}  // namespace ksys::evt
