#include "Game/Actor/Camera/Action/actionCameraEventMovePos.h"

namespace uking::action {

// NON_MATCHING: the secondary CameraAccessor base (whose vptr is stored at 0x20) is not
// modelled yet, so the generated ctor only writes one vptr instead of two.
CameraEventMovePos::CameraEventMovePos(const InitArg& arg) : CameraEventMovePosBase(arg) {}

}  // namespace uking::action
