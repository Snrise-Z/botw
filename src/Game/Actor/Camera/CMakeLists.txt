add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  ICamera.h
  actCamera.h
  actCameraAccessor.cpp
  actCameraAccessor.h
)
