#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Matches awareness sources whose actor has the configured tag.
class HasConfiguredTagActorFilter : public ksys::act::AwarenessFilter {
public:
    explicit HasConfiguredTagActorFilter(const sead::SafeString& tag) : mTag(tag) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;

private:
    /* 0x28 */ sead::SafeString mTag;
};
KSYS_CHECK_SIZE_NX150(HasConfiguredTagActorFilter, 0x38);

}  // namespace uking::ai
