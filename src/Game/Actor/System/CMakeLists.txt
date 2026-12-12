add_subdirectory(Action)

target_sources(uking PRIVATE
    actMessageReceiverLink.h
    actMessageReceiverPriestBossIronBallCtrl.cpp
    actMessageReceiverPriestBossIronBallCtrl.h
    actMessageReceiverPriestBossPhaseEndState.cpp
    actMessageReceiverPriestBossPhaseEndState.h
    actMessageReceiverPriestBossSearchSlotState.cpp
    actMessageReceiverPriestBossSearchSlotState.h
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
    actMotorcycleMgr.cpp
    actMotorcycleMgr.h
    actSpinLock.h
    actWolfLinkMgr.cpp
    actWolfLinkMgr.h
    )
