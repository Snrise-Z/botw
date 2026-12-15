#pragma once

#include <framework/seadInfLoopChecker.h>
#include <framework/seadTask.h>
#include <framework/seadTaskParameter.h>
#include <prim/seadDelegateEventSlot.h>
#include <prim/seadSafeString.h>
#include "Game/Framework/frmSoundCalcThread.h"
#include "Game/SystemPauseMgr.h"
#include "KingSystem/Framework/frmRootTaskParam.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/Volante/vltCameraMgrTask.h"

namespace sead {
class Heap;
}

namespace ksys::frm {
class SeadController;
}

namespace uking::frm {

class System;

/// The settings for sead::HostIOMgr that RootTask configures.
/// sead's HostIOMgr::Parameter is not modelled in this tree, so its TaskParameter base and the
/// fields written here are declared explicitly; the layout matches the original binary.
struct HostIOMgrParameter : sead::TaskParameter {
    u32 heapSize;   // 0x238
    u32 heapSize2;  // 0x23c
    u32 heapSize3;  // 0x240
    u32 _244;       // 0x244
    u32 _248;       // 0x248
    u32 flags;      // 0x24c
    bool _250;      // 0x250
};
KSYS_CHECK_SIZE_NX150(HostIOMgrParameter, 0x28);

/// The very first task of the game. It sets up the heaps, threads and subsystems needed to
/// boot and then drives the game every frame.
class RootTask : public sead::Task {
    SEAD_RTTI_OVERRIDE(RootTask, sead::Task)

public:
    RootTask(const sead::TaskConstructArg& arg);
    ~RootTask() override;

    void prepare() override;
    void enter() override;
    void exit() override;
    void calc() override;

private:
    enum class State : u8 {
        Init = 0,
        WaitForSoundThread = 1,
        PreInitialize = 2,
        WaitForPreInitialize = 3,
        Initialize = 4,
        PostInitialize = 5,
        PreSetup = 6,
        Setup = 7,
        WaitForSystemReady = 8,
        Run = 9,
    };

    void onInfLoop(const sead::InfLoopChecker::InfLoopParam&);

    u8 mState;                                                   // 0x200
    u8 _201[0x7];                                                // 0x201
    System* mSystem;                                             // 0x208
    sead::Heap* mErrorViewerHeap;                                // 0x210
    sead::Heap* mKingSystemHeap;                                 // 0x218
    sead::Heap* mVolanteHeap;                                    // 0x220
    ksys::frm::SeadController* mSeadController;                  // 0x228
    HostIOMgrParameter mHostioParameter;                         // 0x230
    ksys::vlt::CameraMgrTask::Parameter mCameraMgrTaskParam;     // 0x258
    ksys::frm::RootTaskParam mRootTaskParam;                     // 0x268
    SystemPauseMgr mSystemPauseMgr;                              // 0x348
    SoundCalcThread* mSoundCalcThread;                           // 0x358
    sead::InfLoopChecker::InfLoopEvent::Slot mInfLoopEventSlot;  // 0x360
};
KSYS_CHECK_SIZE_NX150(RootTask, 0x3d0);

}  // namespace uking::frm
