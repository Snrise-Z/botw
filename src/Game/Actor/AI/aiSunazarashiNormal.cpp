#include "Game/Actor/AI/aiSunazarashiNormal.h"

namespace uking::ai {

SunazarashiNormal::SunazarashiNormal(const InitArg& arg) : PreyNormal(arg) {}

SunazarashiNormal::~SunazarashiNormal() = default;

// The sunazarashi never walks all the way to its interest target, so it always treats it as
// unreachable and keeps the normal state.
bool SunazarashiNormal::isInterestTargetReachable() {
    return false;
}

}  // namespace uking::ai
