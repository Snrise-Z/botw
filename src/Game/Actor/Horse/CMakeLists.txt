add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actHorseBase.h
  actHorseMgr.h
  actWildHorseMgr.h
  HorseColorInfoMgr.cpp
  HorseColorInfoMgr.h
)
