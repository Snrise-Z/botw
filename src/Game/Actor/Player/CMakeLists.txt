add_subdirectory(AI)
add_subdirectory(Action)

target_sources(uking PRIVATE
  actArmorEffect.h
  actCarriedItemSlots.cpp
  actCarriedItemSlots.h
  actCarryBoxItemSlot.cpp
  actCarryBoxItemSlot.h
  actCarryBoxLaunchParams.h
  actPlayerBase.cpp
  actPlayerBase.h
  actPlayerRagdollPhysics.h
  actIPlayer.h
  actPlayer.h
  actPlayerCarryBoxMgr.cpp
  actPlayerCarryBoxMgr.h
  actPlayerClimbPhysics.cpp
  actPlayerClimbPhysics.h
  actPlayerInfo.cpp
  actPlayerInfo.h
  actPlayerInfoBase.cpp
  actPlayerInfoStub.cpp
  actShieldSurfingPhysics.cpp
  actShieldSurfingPhysics.h
  actWakeBoardPhysics.cpp
  actWakeBoardPhysics.h
)
