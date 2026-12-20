add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actCameraUtil.h
  ICamera.h
  actCamera.cpp
  actCamera.h
  actCameraAccessor.cpp
  actCameraAccessor.h
  actCameraControlBlock.h
  actCameraEditPackNames.h
  actCameraEventMultiTalkTargetMaybe.cpp
  actCameraEventMultiTalkTargetMaybe.h
  actCameraEventMultiTalkTargetInfo.h
  actCameraPackRequestArg.h
  actCameraPose.h
  actCameraSnapshotState.h
  actCameraState.h
  actCameraTargetLink.h
  actCameraTargetLinkMaybe.h
  actEditCamera.h
)
