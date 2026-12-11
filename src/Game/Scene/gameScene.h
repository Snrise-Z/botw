#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>

#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Utils/Thread/Event.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

// TODO: These engine classes have not been decompiled yet. They are declared here (with their
// original sizes) so that GameScene's constructor / destructor call the right functions. Move them
// to their own headers once they are implemented.

class StageFactory {
public:
    StageFactory();
    ~StageFactory();

private:
    u8 _x[0x10];
};
KSYS_CHECK_SIZE_NX150(StageFactory, 0x10);

class ControllerCalcModeSelector {
public:
    ControllerCalcModeSelector();
    ~ControllerCalcModeSelector();

private:
    u8 _x[0x10];
};
KSYS_CHECK_SIZE_NX150(ControllerCalcModeSelector, 0x10);

class ButtonComboChecker {
public:
    ButtonComboChecker();
    ~ButtonComboChecker();

private:
    u8 _x[0x40];
};
KSYS_CHECK_SIZE_NX150(ButtonComboChecker, 0x40);

class GameSceneTaskMgr {
public:
    GameSceneTaskMgr();
    ~GameSceneTaskMgr();

    void init(const sead::SafeString& name, sead::Heap* heap, void* x, int y);

    u32 flags() const { return mFlags; }  // 0x70
    void setFlags(u32 flags) { mFlags = flags; }

private:
    u8 _x[0x70];
    u32 mFlags;  // 0x70
    u8 _x2[0x4];
};
KSYS_CHECK_SIZE_NX150(GameSceneTaskMgr, 0x78);

class PosTrackerUploadScheduler {
public:
    PosTrackerUploadScheduler();
    ~PosTrackerUploadScheduler();

private:
    u8 _x[0x48];
};
KSYS_CHECK_SIZE_NX150(PosTrackerUploadScheduler, 0x48);

}  // namespace uking

namespace ksys {

class DrawMethodList {
public:
    DrawMethodList();
    ~DrawMethodList();

private:
    u8 _x[0x160];
};
KSYS_CHECK_SIZE_NX150(DrawMethodList, 0x160);

namespace res {

class TextureHandleSet {
public:
    TextureHandleSet();
    ~TextureHandleSet();

private:
    u8 _x[0x20];
};
KSYS_CHECK_SIZE_NX150(TextureHandleSet, 0x20);

}  // namespace res

namespace frm {

class DebugStatus {
public:
    DebugStatus(const sead::SafeString& name, bool a);
    ~DebugStatus();

private:
    u8 _x[0x110];
};
KSYS_CHECK_SIZE_NX150(DebugStatus, 0x110);

template <typename T>
class MessageReceivingStateMachine {
public:
    MessageReceivingStateMachine();
    ~MessageReceivingStateMachine();

    void* factory;  // 0x30 (0x1d0)
    void* state;    // 0x38 (0x1d8)
    void* _40;      // 0x40 (0x1e0)

private:
    u8 _x[0x30];
    u8 _x2[0x30];
};

}  // namespace frm

}  // namespace ksys

namespace uking {

class GameScene {
public:
    GameScene();
    virtual ~GameScene();

    bool ret0();
    void m11_null();

    bool initialize(sead::Heap* heap);

    static void setInstance2();
    static void setInstance3();

    static bool isOpenWorldDemo() { return sIsOpenWorldDemo; }

private:
    struct Unk120 {
        u8 flags0;  // 0x120
        u8 flags1;  // 0x121
        u8 _2[0xe];
    };
    KSYS_CHECK_SIZE_NX150(Unk120, 0x10);

    // Fields following the state machine; contains the two stage heaps.
    struct Unk258 {
        u8 _0[0x28];
        sead::Heap* stage_binder_heap;  // 0x280
        sead::Heap* task_mgr_heap;      // 0x288
        void* _30;                      // 0x290
        void* _38;                      // 0x298
        void* _40;                      // 0x2a0
        void* _48;                      // 0x2a8
    };

    struct Unk838 {
        u8 _0[8];
        u8 flags;  // 0x840
        u8 _9[7];
    };

    sead::FixedSafeString<256> m_8;                                      // 0x08
    Unk120 m_120;                                                        // 0x120
    sead::FixedSafeString<64> m_130;                                     // 0x130
    u8 _188[0x18];                                                       // 0x188
    ksys::frm::MessageReceivingStateMachine<GameScene> m_state_machine;  // 0x1a0
    u8 _218[0x40];                                                       // 0x218
    Unk258 m_258;                                                        // 0x258
    StageFactory m_stage_factory;                                        // 0x2b0
    ksys::res::Handle m_env_handle;                                      // 0x2c0
    ControllerCalcModeSelector m_controller_mode;                        // 0x310
    ButtonComboChecker m_button_combo;                                   // 0x320
    ksys::DrawMethodList m_draw_methods;                                 // 0x360
    ksys::frm::DebugStatus m_debug_status1;                              // 0x4c0
    ksys::frm::DebugStatus m_debug_status2;                              // 0x5d0
    u8 _6e0[0x20];                                                       // 0x6e0
    ksys::res::TextureHandleSet m_texture_handles;                       // 0x700
    sead::FixedSafeString<256> m_720;                                    // 0x720
    Unk838 m_838;                                                        // 0x838
    sead::FixedSafeString<32> m_848;                                     // 0x848
    sead::FixedSafeString<32> m_880;                                     // 0x880
    u8 _8b8[0x18];                                                       // 0x8b8
    u8 _8d0[0x08];                                                       // 0x8d0
    GameSceneTaskMgr m_task_mgr;                                         // 0x8d8
    ksys::Event m_event;                                                 // 0x950
    PosTrackerUploadScheduler m_pos_tracker;                             // 0x990
    u8 _9d8[0x8];                                                        // 0x9d8

    static bool sIsOpenWorldDemo;
    static GameScene* sInstance;

    void initializeGraphicsLayer_();
    void initGlobalParamE3TipsActorAndPlacement();
};
KSYS_CHECK_SIZE_NX150(GameScene, 0x9e0);

}  // namespace uking
