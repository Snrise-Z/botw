#pragma once

#include "Game/Actor/Action/actionNavMeshMoveBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class NavMeshWalk : public NavMeshMoveBase {
    SEAD_RTTI_OVERRIDE(NavMeshWalk, NavMeshMoveBase)
public:
    explicit NavMeshWalk(const InitArg& arg);

protected:
    void playMoveAS() override;
};

}  // namespace uking::action
