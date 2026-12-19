#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor has the IsPressBreakByEnNPC tag.
class IsPressBreakByEnNpcActorFilter : public ksys::act::AwarenessFilter {
public:
    ~IsPressBreakByEnNpcActorFilter() override = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
