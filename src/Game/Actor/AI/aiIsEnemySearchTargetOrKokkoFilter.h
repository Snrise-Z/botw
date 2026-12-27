#pragma once

#include "Game/Actor/AI/aiIsEnemySearchTargetFilter.h"

namespace uking::ai {

/// Includes Cuccos in the enemy's sound search unless the search flags exclude them.
class IsEnemySearchTargetOrKokkoFilter : public IsEnemySearchTargetFilter {
public:
    IsEnemySearchTargetOrKokkoFilter(ksys::act::Actor* actor,
                                     const ksys::act::BaseProcLink& target_link, u8 flags)
        : IsEnemySearchTargetFilter(actor) {
        mTargetLink = &target_link;
        mFlags = flags;
    }

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsEnemySearchTargetOrKokkoFilter, 0x40);

}  // namespace uking::ai
