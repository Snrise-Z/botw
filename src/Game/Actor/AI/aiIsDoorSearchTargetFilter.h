#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace uking::ai {

class IsDoorSearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsDoorSearchTargetFilter, 0x28);

}  // namespace uking::ai
