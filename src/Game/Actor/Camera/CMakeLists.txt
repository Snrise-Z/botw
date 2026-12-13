add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actCameraAccessor.cpp
  ICamera.h
  actCameraAccessor.h
  actCameraUtil.h
)
