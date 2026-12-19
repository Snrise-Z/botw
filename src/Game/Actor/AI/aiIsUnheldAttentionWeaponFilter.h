#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is a weapon that is not held by another actor and that
/// still allows attention.
class IsUnheldAttentionWeaponFilter : public ksys::act::AwarenessFilter {
public:
    ~IsUnheldAttentionWeaponFilter() override = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
