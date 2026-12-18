add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actHorseBase.h
  actHorseCallState.h
  actHorseEntry.h
  actHorseJumpChecker.h
  actHorseMgr.cpp
  actHorseMgr.h
  actHorseReins.h
  actWildHorseMgr.h
  HorseColorInfoMgr.cpp
  HorseColorInfoMgr.h
)
