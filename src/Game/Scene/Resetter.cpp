#include "Game/Scene/Resetter.h"

namespace uking {

// NON_MATCHING: only createInstance is affected; the member initialisation order is identical but
// the compiler hoists the second safe string's setup and delays the disposer's bookkeeping.
SEAD_SINGLETON_DISPOSER_IMPL(Resetter)

}  // namespace uking
