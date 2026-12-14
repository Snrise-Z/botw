add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actCameraUtil.h
  ICamera.h
  actCamera.h
  actCameraAccessor.cpp
  actCameraAccessor.h
  actCameraControlBlock.h
  actCameraPose.h
  actCameraSnapshotState.h
  actCameraState.h
)
