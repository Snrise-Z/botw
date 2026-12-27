#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class NavMeshNonAvoidPlayer : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(NavMeshNonAvoidPlayer, ksys::act::ai::Behavior)
public:
    explicit NavMeshNonAvoidPlayer(const InitArg& arg);
    ~NavMeshNonAvoidPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ s32 mNavMeshTargetIdx = -1;
};
KSYS_CHECK_SIZE_NX150(NavMeshNonAvoidPlayer, 0x30);

}  // namespace uking::behavior
