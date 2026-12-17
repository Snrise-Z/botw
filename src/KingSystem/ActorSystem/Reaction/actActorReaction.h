#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::reaction {

/// Reaction actor: an actor whose only purpose is to expose a reaction unit so that
/// other systems (e.g. the physics contact handlers) can query it.
class ActorReaction : public act::Actor {
    SEAD_RTTI_OVERRIDE(ActorReaction, act::Actor)
public:
    explicit ActorReaction(const CreateArg& arg) : act::Actor(arg) {
        mJobPriority = 2;
        getJobHandler(act::JobType::PreCalc) = nullptr;
        getJobHandler(act::JobType::Calc1) = nullptr;
        getJobHandler(act::JobType::Calc2) = nullptr;
    }
    ~ActorReaction() override;

    // ActorReaction overrides these two Actor virtuals with empty functions.
    void preCalc() override;
    void postCalc() override;

    /// Extra virtual slot that ActorReaction has after all of Actor's virtuals. It is only
    /// reachable through its vtable entry and its implementation does nothing.
    virtual void nullsub_7100EBF718();

    static ActorReaction* construct(const CreateArg& arg, sead::Heap* heap);
};
KSYS_CHECK_SIZE_NX150(ActorReaction, 0x840);

}  // namespace ksys::reaction
