#include "Game/Actor/AI/aiIsSameActorLinkAsFilterTargetFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

namespace uking::ai {

bool IsSameActorLinkAsFilterTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;
    return source->getTargetLink() == mTargetLink;
}

}  // namespace uking::ai
