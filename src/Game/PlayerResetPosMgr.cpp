#include "Game/PlayerResetPosMgr.h"

namespace uking {

// NON_MATCHING: only instruction scheduling differs. The compiler zeroes mCurrentResetPos after
// the memset of the reset position storage instead of before it, which also makes it keep one
// more callee-saved register alive across the memset call.
SEAD_SINGLETON_DISPOSER_IMPL(PlayerResetPosMgr)

}  // namespace uking
