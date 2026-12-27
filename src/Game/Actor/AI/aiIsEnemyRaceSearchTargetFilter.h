#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

/// Matches targets allowed by the actor's EnemyRace profile list or target tag settings.
class IsEnemyRaceSearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    explicit IsEnemyRaceSearchTargetFilter(ksys::act::Actor* actor) : mActor(actor) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;

protected:
    /* 0x28 */ ksys::act::Actor* mActor{};

private:
    /* 0x30 */ u8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(IsEnemyRaceSearchTargetFilter, 0x38);

}  // namespace uking::ai
