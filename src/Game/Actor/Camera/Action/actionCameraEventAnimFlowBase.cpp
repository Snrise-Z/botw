#include "Game/Actor/Camera/Action/actionCameraEventAnimFlowBase.h"

namespace uking::action {

// NON_MATCHING: check-fn reports a wrong function call because CameraEventAnimBase's constructor
// has no mangled name in uking_functions.csv yet, so the callee cannot be resolved by name. The
// emitted instruction calls the very same constructor; there is no other difference.
CameraEventAnimFlowBase::CameraEventAnimFlowBase(const InitArg& arg) : CameraEventAnimBase(arg) {}

}  // namespace uking::action
