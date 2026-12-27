#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProcLink;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources that are enemies or that have been marked as search targets.
class IsEnemySearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    explicit IsEnemySearchTargetFilter(ksys::act::Actor* actor) : mActor(actor) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ ksys::act::Actor* mActor{};

protected:
    /* 0x30 */ u8 mFlags{};
    /* 0x38 */ const ksys::act::BaseProcLink* mTargetLink{};
};
KSYS_CHECK_SIZE_NX150(IsEnemySearchTargetFilter, 0x40);

}  // namespace uking::ai
