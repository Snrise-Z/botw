#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace evfl {
struct ResAction;
}

namespace ksys::evt {

class ActorBase;

/// Base class for the actions that belong to an event actor.
///
/// Only the parts that are needed by ActorBase are modelled so far.
class ActionBase {
    SEAD_RTTI_BASE(ActionBase)

public:
    ActionBase(const evfl::ResAction* action, ActorBase* parent);
    virtual ~ActionBase();

    const evfl::ResAction* getResAction() const { return mResAction; }

    virtual bool m4();
    virtual void m5(bool, bool);
    virtual bool m6();
    virtual void m7(bool, bool);
    virtual void play();

private:
    ActorBase* mParent;                 // 0x08
    u8 _10[0x710 - 0x10];               // 0x10
    const evfl::ResAction* mResAction;  // 0x710
};

}  // namespace ksys::evt
