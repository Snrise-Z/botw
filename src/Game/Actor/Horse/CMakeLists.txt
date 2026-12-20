add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actHorseBase.h
  actHorseCallState.h
  actHorseEntry.h
  actHorseJumpChecker.h
  actHorseMgr.cpp
  actHorseMgr.h
  actHorseObject.cpp
  actHorseObject.h
  actHorseReins.h
  HorseColorInfoMgr.cpp
  HorseColorInfoMgr.h
)
