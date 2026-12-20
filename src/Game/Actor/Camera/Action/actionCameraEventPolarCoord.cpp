#define CAMERA_EVENT_POLAR_COORD_EMIT_OUT_OF_LINE_DTOR
#include "Game/Actor/Camera/Action/actionCameraEventPolarCoord.h"

namespace uking::action {

CameraEventPolarCoord::CameraEventPolarCoord(const InitArg& arg) : CameraEvent(arg) {}

CameraEventPolarCoord::~CameraEventPolarCoord() = default;

}  // namespace uking::action
