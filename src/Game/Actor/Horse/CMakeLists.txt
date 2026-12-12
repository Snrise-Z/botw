add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actHorseMgr.h
  actWildHorseMgr.h
  HorseColorInfoMgr.cpp
  HorseColorInfoMgr.h
)
