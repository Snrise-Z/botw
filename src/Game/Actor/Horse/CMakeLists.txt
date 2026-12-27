add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actHorseBase.cpp
  actHorseBase.h
  actHorseCallNavMeshQuery.cpp
  actHorseCallNavMeshQuery.h
  actHorseCallState.h
  actHorseEntry.h
  actHorseJumpChecker.cpp
  actHorseJumpChecker.h
  actHorseLegIk.cpp
  actHorseLegIk.h
  actHorseMgr.cpp
  actHorseMgr.h
  actHorseObject.cpp
  actHorseObject.h
  actHorseReins.cpp
  actHorseReins.h
  HorseColorInfoMgr.cpp
  HorseColorInfoMgr.h
)
