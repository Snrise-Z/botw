add_subdirectory(Action)

target_sources(uking PRIVATE
  AreaEntry.h
  AreaEntryArray.h
  AreaLocationInfo.h
  AreaLocationMgr.cpp
  AreaLocationMgr.h
  AreaLocationMgr_UnknownBase2.h
  MessageReceiverArea.cpp
  MessageReceiverAreaInOut.h
  MessageReceiverAreaLocation.h
  actAirWall.cpp
  actAirWall.h
  actArea.cpp
  actArea.h
  actAreaActor.cpp
  actAreaActor.h
  actAreaManagement.cpp
  actAreaManagement.h
  actSweepCollision.cpp
  actSweepCollision.h
)
