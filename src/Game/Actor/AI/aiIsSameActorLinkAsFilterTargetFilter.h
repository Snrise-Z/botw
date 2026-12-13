#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

/// Matches awareness sources that refer to the same actor as the given link.
class IsSameActorLinkAsFilterTargetFilter : public ksys::act::AwarenessFilter {
public:
    explicit IsSameActorLinkAsFilterTargetFilter(const ksys::act::BaseProcLink* target) {
        if (target)
            mTargetLink = *target;
    }
    ~IsSameActorLinkAsFilterTargetFilter() override = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(IsSameActorLinkAsFilterTargetFilter, 0x38);

}  // namespace uking::ai
