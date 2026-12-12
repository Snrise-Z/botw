add_subdirectory(Action)

target_sources(uking PRIVATE
  actMessageReceiverLink.h
  actMessageReceiverRepairWeapon.cpp
  actMessageReceiverRepairWeapon.h
  actMessageReceiverSetActorFlag13Maybe.cpp
  actMessageReceiverSetActorFlag13Maybe.h
  actMessageReceiverSetParentActor.cpp
  actMessageReceiverSetParentActor.h
  actMessageReceiverUnsetParentActor.cpp
  actMessageReceiverUnsetParentActor.h
  actMessageReceiverWeaponHitNoDamage.cpp
  actMessageReceiverWeaponHitNoDamage.h
)
