add_subdirectory(Action)

target_sources(uking PRIVATE
  AreaLocationMgr.cpp
  AreaLocationMgr.h
  actAirWall.cpp
  actAirWall.h
  actArea.cpp
  actArea.h
  actAreaActor.cpp
  actAreaActor.h
  actSweepCollision.cpp
  actSweepCollision.h
)
