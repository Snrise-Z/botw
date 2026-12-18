#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actAiActionBase.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace ksys::act {
class Actor;
}

namespace ksys::act::ai {
class ActionBase;
struct InlineParamPack;
}  // namespace ksys::act::ai

namespace sead {
class Heap;
}

namespace uking::action {

/// Base class for the small state machines that drive an actor's action-specific behaviour.
class ASController {
    SEAD_RTTI_BASE(ASController)
public:
    explicit ASController(ksys::act::ai::ActionBase* owner) : mOwner(owner) {}
    virtual ~ASController() = default;

    virtual bool isFailed() const;
    virtual bool isFinished() const;
    virtual bool isChangeable() const;
    virtual bool init(sead::Heap* heap);
    virtual void enter(ksys::act::ai::InlineParamPack* params);
    virtual void calc();
    virtual void leave();
    virtual void loadParams();
    /// Handles a message forwarded by the owning action. Returns whether it was handled.
    virtual bool handleMessage(const ksys::Message& message) { return true; }

    ksys::act::Actor* getActor() const { return mOwner->getActor(); }

    void resetFlags() { mFlags.makeAllZero(); }

protected:
    enum class Flag : u8 {
        Finished = 1 << 0,
        Failed = 1 << 1,
        Changeable = 1 << 2,
    };

    // 0x08: the action that owns this controller.
    ksys::act::ai::ActionBase* mOwner{};
    // 0x10
    sead::TypedBitFlag<Flag> mFlags{};
};
KSYS_CHECK_SIZE_NX150(ASController, 0x18);

}  // namespace uking::action
