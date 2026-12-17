#pragma once

#include "KingSystem/ActorSystem/actAiQuery.h"

namespace uking::query {

/// Queries a state of the player. The `PlayerState` parameter selects which state is checked,
/// for example whether the player is climbing, is using a rune or is riding a horse.
class CheckPlayerState : public ksys::act::ai::Query {
    SEAD_RTTI_OVERRIDE(CheckPlayerState, Query)
public:
    explicit CheckPlayerState(const InitArg& arg);
    ~CheckPlayerState() override;
    int doQuery() override;

    void loadParams() override;
    void loadParams(const evfl::QueryArg& arg) override;

protected:
    /// The index of the player state checked by doQuery(), i.e. the `PlayerState` parameter.
    int* mPlayerState{};
};

}  // namespace uking::query
