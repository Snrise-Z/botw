#pragma once

#include <basis/seadTypes.h>
#include <heap/seadHeap.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>

#include "Game/PosTrackerUploadScheduler.h"
#include "Game/Scene/ButtonComboChecker.h"
#include "Game/Scene/ControllerCalcModeSelector.h"
#include "Game/Scene/StageBinder.h"
#include "Game/Scene/StageFactory.h"
#include "Game/Scene/gameSceneDrawMethod.h"
#include "Game/Scene/gameSceneTaskMgr.h"
#include "KingSystem/Framework/frmDebugStatus.h"
#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/Graphics/DrawMethodList.h"
#include "KingSystem/Graphics/FixedDrawMethodList.h"
#include "KingSystem/Graphics/aglLayer.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Resource/resTextureHandleSet.h"
#include "KingSystem/System/KingEditor.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Thread/Event.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Framework;
class OrthoCamera;
class OrthoProjection;
class Thread;
}  // namespace sead

namespace nn::err {
/// Shows the error dialog that tells the player their add-on content version is unsupported.
void ShowUnacceptableAddOnContentVersionError();
}  // namespace nn::err

namespace uking {

/// States of the GameScene state machine that are selected when the scene starts up.
extern ksys::frm::StateBase sStageMgrState;
extern ksys::frm::StateBase sNewSaveState;
/// Whether the game is running its first launch and still has to create a save.
extern bool sIsFirstLaunch;

void initStageChangeRequestStrings();
void setSomePosition(const sead::Vector3f& pos);

namespace act {
/// Returns the handler that decides which demo (cutscene) the actor system plays.
void* getDemoHandler();
/// Resets the camera statistics used by the remains (blood moon) background.
void resetRemainsBGCameraStatics();
}  // namespace act

/// Entry point of the game's main scene. It owns the stage, the actor heaps and the state machine
/// that drives the game flow.
class GameScene {
public:
    struct InitArg {
        sead::Heap* heap;
        sead::Framework* framework;
    };

    /// Message transceiver and state machine used to receive messages from the actor system.
    class MessageTransceiver : public ksys::MessageTransceiverBase,
                               public ksys::frm::MessageReceivingStateMachine<GameScene> {
    public:
        explicit MessageTransceiver(GameScene* owner)
            : ksys::frm::MessageReceivingStateMachine<GameScene>(owner),
              mAdapter(static_cast<ksys::MessageReceiver*>(this)) {
            registerReceiver(mAdapter);
        }
        ~MessageTransceiver() override { deregisterReceiver(mAdapter); }

        ksys::MessageReceiverEx* getReceiver() override { return &mAdapter; }

        void changeState(ksys::frm::StateBase* state) {
            mImpl.changeState(state);
            mImpl.replaceState();
        }

    private:
        ksys::MessageReceiverAdapter mAdapter;  // 0x90
    };
    KSYS_CHECK_SIZE_NX150(MessageTransceiver, 0xc8);

    /// Editor component that exposes the game scene's state to the debug editor.
    class EditorComponent : public ksys::KingEditorComponent {
    public:
        const char* getName() const override;
        void syncData(char* data) override;
    };

    GameScene();

    virtual void requestChangeStage();
    virtual void requestChangeStageWithFlag();
    virtual void requestChangeStageWithPos();
    virtual void requestChangeStageWithPosName();
    virtual bool canRequestChangeSceneMaybe();
    virtual void setSceneChangeEventFlow();

    SEAD_RTTI_BASE(GameScene)

    virtual ~GameScene();

    /// Unused virtual hooks: neither of them is called or overridden anywhere in the original
    /// binary, so their purpose is unknown. This one always returns false.
    virtual bool unusedBoolHook();
    /// Unused virtual hook whose body is empty.
    virtual void unusedHook();

    virtual void StageMgrEnter();
    virtual void StageMgrRun();
    virtual void StageMgrLeave();
    virtual void StageMgrReceiveMessage();

    virtual void StageSelectEnter();
    virtual void StageSelectRun();
    virtual void StageSelectLeave();
    virtual void StageSelectReceiveMessage();

    virtual void StageTransitionEnter();
    virtual void StageTransitionRun();
    virtual void StageTransitionLeave();
    virtual void StageTransitionReceiveMessage();

    virtual void LunchTitleEnter();
    virtual void LunchTitleRun();
    virtual void LunchTitleLeave();
    virtual void LunchTitleReceiveMessage();

    virtual void NewSaveEnter();
    virtual void NewSaveRun();
    virtual void NewSaveLeave();
    virtual void NewSaveReceiveMessage();

    virtual void PatchErrorEnter();
    virtual void PatchErrorRun();
    virtual void PatchErrorLeave();
    virtual void PatchErrorReceiveMessage();

    bool initialize(const InitArg& arg);

    void preCalc(sead::Framework*& framework);
    void calcAndRunStateMachine(sead::Framework*& framework);
    void postCalc(sead::Framework*& framework);

    static void setInstance2();
    static void setInstance3();

    static bool isOpenWorldDemo() { return sIsOpenWorldDemo; }

private:
    void initializeGraphicsLayer_();
    void initGlobalParamE3TipsActorAndPlacement();

    // Binds a GameScene member function so that it can be run on a worker thread.
    using ThreadDelegate = sead::Delegate2<GameScene, sead::Thread*, s64>;
    // Callback bound to each draw method in the fixed draw method list.
    using DrawMethodFunction = sead::Delegate1<GameSceneDrawMethod, s32>;

    sead::FixedSafeString<256> _8;   // 0x008
    u8 _120 = 0;                     // 0x120
    u8 _121 = 0;                     // 0x121
    u8 _122[0x2];                    // 0x122
    u32 _124 = 0;                    // 0x124
    void* _128 = nullptr;            // 0x128
    sead::FixedSafeString<64> _130;  // 0x130

    MessageTransceiver mMessageTransceiver;  // 0x188

    void* _250 = nullptr;            // 0x250
    ThreadDelegate mThreadDelegate;  // 0x258
    u16 _278 = 0;                    // 0x278
    u8 _27a[0x6];                    // 0x27a

    sead::Heap* mStageHeap = nullptr;           // 0x280
    sead::Heap* mStageBinderHeap = nullptr;     // 0x288
    void* _290 = nullptr;                       // 0x290
    void* _298 = nullptr;                       // 0x298
    StageBinder* mActiveStageBinder = nullptr;  // 0x2a0
    StageBinder* mStageBinder = nullptr;        // 0x2a8

    StageFactory mStageFactory;                              // 0x2b0
    ksys::res::Handle mEnvHandle;                            // 0x2c0
    ControllerCalcModeSelector mControllerCalcModeSelector;  // 0x310
    ButtonComboChecker mButtonComboChecker;                  // 0x320

    ksys::frm::StateBase* mStageState = nullptr;   // 0x348 (state queued for a stage change)
    sead::OrthoProjection* mProjection = nullptr;  // 0x350
    sead::OrthoCamera* mCamera = nullptr;          // 0x358

    ksys::FixedDrawMethodList<3> mDrawMethods;  // 0x360
    u8 _4a8[0x18];                              // 0x4a8 (purpose unknown)

    ksys::frm::DebugStatus mDebugStatus1;  // 0x4c0
    ksys::frm::DebugStatus mDebugStatus2;  // 0x5d0

    void* _6e0[4] = {};  // 0x6e0

    ksys::res::TextureHandleSet mTextureHandles;  // 0x700
    sead::FixedSafeString<256> _720;              // 0x720

    ksys::StringBoard mStringBoard;  // 0x838
    u8 _840 = 0;                     // 0x840
    u8 _841[0x7];                    // 0x841
    sead::FixedSafeString<32> _848;  // 0x848
    sead::FixedSafeString<32> _880;  // 0x880

    u8 _8b8[0xc];          // 0x8b8
    u32 _8c4 = 0;          // 0x8c4
    u32 _8c8 = 0;          // 0x8c8
    void* _8d0 = nullptr;  // 0x8d0 (8-byte helper; its empty destructor has no effect)

    GameSceneTaskMgr mTaskMgr;  // 0x8d8

    u8 _938 = 0;                 // 0x938
    u8 _939[0x3];                // 0x939
    u32 _93c = 0;                // 0x93c
    u32 _940 = 0;                // 0x940
    u32 _944 = 0;                // 0x944
    sead::Atomic<u32> _948 = 0;  // 0x948
    u8 _94c[0x4];                // 0x94c

    ksys::Event mEvent;                     // 0x950
    PosTrackerUploadScheduler mPosTracker;  // 0x990
    u8 _9d8[0x8] = {};                      // 0x9d8

    static bool sIsOpenWorldDemo;           // 0x71025cb0ec
    static bool sIsOpenWorldDemoForced;     // 0x71025cb0eb
    static bool sIsOpenWorldDemoRequested;  // 0x71025cb0ed
    static GameScene* sInstance;
};
KSYS_CHECK_SIZE_NX150(GameScene, 0x9e0);

bool areGameBootupResourcesReady(GameScene* scene);
void finalizeGameBootup(GameScene* scene);

/// Restarts the stage after the game over screen, at the position stored in the save data.
/// The body (0x71007aef94) has not been decompiled yet; only its signature is known.
void restartStageAfterGameOver();

/// Returns whether the stage is being restarted after a game over without being unloaded first.
/// The body (0x71007af558) has not been decompiled yet; only its signature is known.
bool isGameOverRestartWithoutUnload();

/// Marks the stage as being restarted after a game over and recovers the player's life if the
/// stage is not unloaded.
/// The body (0x71007af58c) has not been decompiled yet; only its signature is known.
void setIsRestartStageFromGameOver();

/// Starts unloading the stage for the game over screen.
/// The body (0x71007beb20) has not been decompiled yet; only its signature is known.
void appearGameOver_();

/// Resets the game scene state before the scene change requested by an action.
void resetGameSceneForChangeScene();

/// Requests the fade of type @a fade_type for the pending scene change.
void gameSceneSetFadeType(u64 fade_type);

/// Returns whether the loading screen has started (in which case a reset cannot begin yet).
bool hasLoadingScreenStarted();

/// Marks that the final stage generation step still has to run during pre-calc.
void gameSceneSetNeedStageGenFinalStepInPreCalc();
/// Returns whether the final stage generation step still has to run during pre-calc.
bool gameSceneIsNotNeedStageGenFinalStepInPreCalc();

/// Requests the scene change to @a map_name at @a pos_name, using the given start type.
void requestChangeScene(const sead::SafeString& map_name, const sead::SafeString& pos_name,
                        s32 start_type, bool is_stage_select);

/// Performs the scene change to @a map_name at @a pos_name, using the given start type. This is
/// the function that requestChangeScene() forwards to through sChangeSceneImpl.
/// The body (0x71007bbd98) has not been decompiled yet; only its signature is known.
void changeSceneImpl(const sead::SafeString& map_name, const sead::SafeString& pos_name,
                     s32 start_type, bool is_stage_select);

}  // namespace uking
