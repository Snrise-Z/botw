add_subdirectory(Action)

target_sources(uking PRIVATE
  AreaLocationInfo.h
  AreaLocationMgr.cpp
  AreaLocationMgr.h
  MessageReceiverAreaInOut.h
  MessageReceiverAreaLocation.h
  actAirWall.cpp
  actAirWall.h
  actArea.cpp
  actArea.h
  actAreaActor.cpp
  actAreaActor.h
  actSweepCollision.cpp
  actSweepCollision.h
)
