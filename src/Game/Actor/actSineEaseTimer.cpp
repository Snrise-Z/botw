#include "Game/Actor/actSineEaseTimer.h"

namespace uking::act {

// NON_MATCHING: the two adjacent float fields are initialized with two 32-bit stores instead of
// one packed 64-bit store; the result is identical.
SineEaseTimer::SineEaseTimer() : mProgress(0), mScale(1.0f), _10(0), _18(0) {}

}  // namespace uking::act
