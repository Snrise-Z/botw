add_subdirectory(Action)

target_sources(uking PRIVATE
    actMessageReceiverGiveUpPosOnNavMesh.cpp
    actMessageReceiverGiveUpPosOnNavMesh.h
    actMessageReceiverLink.h
    actMessageReceiverNoAvoidDanger.cpp
    actMessageReceiverNoAvoidDanger.h
    actMessageReceiverNoRoamReturn.cpp
    actMessageReceiverNoRoamReturn.h
    actMessageReceiverNoSleepSchedule.cpp
    actMessageReceiverNoSleepSchedule.h
    actMessageReceiverOnBoardMaybe.cpp
    actMessageReceiverOnBoardMaybe.h
    actMessageReceiverPriestBossBananaMode.cpp
    actMessageReceiverPriestBossBananaMode.h
    actMessageReceiverPriestBossCloneCtrl.cpp
    actMessageReceiverPriestBossCloneCtrl.h
    actMotorcycleMgr.cpp
    actMotorcycleMgr.h
    actSpinLock.h
    actWolfLinkMgr.cpp
    actWolfLinkMgr.h
    )
