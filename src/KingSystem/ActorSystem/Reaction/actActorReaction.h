#pragma once

#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::reaction {

/// Reaction actor: an actor whose only purpose is to expose a reaction unit so that
/// other systems (e.g. the physics contact handlers) can query it.
class ActorReaction : public act::Actor {
    SEAD_RTTI_OVERRIDE(ActorReaction, act::Actor)
public:
    explicit ActorReaction(const CreateArg& arg) : act::Actor(arg) {
        _1c0 = 2;
        mJobHandlers[s32(act::JobType::PreCalc)] = nullptr;
        mJobHandlers[s32(act::JobType::Calc1)] = nullptr;
        mJobHandlers[s32(act::JobType::Calc2)] = nullptr;
    }
    ~ActorReaction() override;

    static ActorReaction* construct(const CreateArg& arg, sead::Heap* heap);
};

}  // namespace ksys::reaction
