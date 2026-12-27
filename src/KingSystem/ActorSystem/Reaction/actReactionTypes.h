#pragma once

#include <prim/seadEnum.h>

namespace ksys::reaction {

// SEAD_ENUM stringizes the list for use as reaction names.
// clang-format off
SEAD_ENUM(ReactionType, Default,NormalHit,ImpactHit,ArrowHit,Guard,GuardJust,BitaLockHit,WindBarrierHit,MonsterPunch,WeaponRaiseShock,Woodcutter,TreeSplit,HorseStep,HorseWildStep,Land,PlayerFootStep,EnemyGiantFootStep,AnimalFootStep,EnemyGolemFootStep,PlayerLand,PlayerLadderStep,RemainsFireStep,CommonEnemyFootStep,NpcFootStep,PlayerClimb,GanonBeastStep,GanonStep,BitaLockStart,BitaLockEnd)
SEAD_ENUM(ScaleType, Little,Small,Normal,Large,Big)
// clang-format on

}  // namespace ksys::reaction
