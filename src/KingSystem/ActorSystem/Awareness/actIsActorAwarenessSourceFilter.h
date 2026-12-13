#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {

/// An awareness filter that only accepts actors which are awareness sources.
class IsActorAwarenessSourceFilter : public AwarenessFilter {
public:
    ~IsActorAwarenessSourceFilter() override;
};

}  // namespace ksys::act
