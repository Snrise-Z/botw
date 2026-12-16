#pragma once

#include "KingSystem/Utils/Types.h"

namespace uking::act {

class Enemy;

/// Answers the nav mesh cost queries that the enemy's AI makes. Enemies that are prey use a
/// different, more expensive cost function, which is why they get a PreyNavCostModifier instead.
class EnemyNavCostModifier {
public:
    explicit EnemyNavCostModifier(Enemy* owner) : mOwner(owner) {}
    virtual ~EnemyNavCostModifier();

private:
    /* 0x08 */ Enemy* mOwner;
};
KSYS_CHECK_SIZE_NX150(EnemyNavCostModifier, 0x10);

/// Replaces the given cost modifier with a PreyNavCostModifier and registers the callback that
/// refreshes its horse race settings.
void initPreyNavCostModifier(EnemyNavCostModifier* modifier);

}  // namespace uking::act
