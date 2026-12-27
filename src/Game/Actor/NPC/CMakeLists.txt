target_sources(uking PRIVATE
  actNpc.cpp
  actNpc.h
  actNpcBase.cpp
  actNpcBase.h
  actNpcEquipment.cpp
  actPartsActorList.h
  actTravelerRouteMover.h
)

add_subdirectory(AI)
add_subdirectory(Action)
