#include "Game/Actor/AI/aiIsEnemySearchTargetOrKokkoFilter.h"

#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

bool IsEnemySearchTargetOrKokkoFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;
    auto* link = &source->getTargetLink();
    if (!link->hasProcInCalcState())
        return false;
    if (IsEnemySearchTargetFilter::isMatch(source))
        return true;
    return ksys::act::hasTag(link, ksys::act::tags::TypeKokko) && !(mFlags & 0x10) && !(mFlags & 2);
}

}  // namespace uking::ai
