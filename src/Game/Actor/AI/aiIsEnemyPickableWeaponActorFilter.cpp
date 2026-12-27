#include "Game/Actor/AI/aiIsEnemyPickableWeaponActorFilter.h"

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

// NON_MATCHING: Compiling the base filter separately makes Clang preserve this across the tag
// test. The original omits it from the tail call because the base filter uses only the source.
bool IsEnemyPickableWeaponActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;
    if (ksys::act::hasTag(&source->getTargetLink(), ksys::act::tags::EnemyNotPick))
        return false;
    return IsUnheldAttentionWeaponFilter::isMatch(source);
}

}  // namespace uking::ai
