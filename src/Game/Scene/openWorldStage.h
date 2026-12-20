#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>

#include "Game/Scene/Stage.h"
#include "Game/Scene/StageArg.h"
#include "Game/Scene/StageReceiver.h"
#include "KingSystem/Framework/frmDebugStatus.h"
#include "KingSystem/Framework/frmMessageReceivingStateMachine.h"
#include "KingSystem/Graphics/FixedDrawMethodList.h"
#include "KingSystem/Map/mapProperties.h"
#include "KingSystem/System/DebugBoardBroker2TransceiverRef.h"
#include "KingSystem/System/StringBoard.h"
#include "KingSystem/Utils/Thread/MessageReceiverAdapter.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}  // namespace sead

namespace ksys {
class Message;
namespace phys {
class RigidBodyDividedMeshShapeMgr;
}
namespace act {
class Actor;
}
}  // namespace ksys

namespace uking {

class OpenWorldStage;

/// The richer stage interface used by the stages that implement a whole open world or a dungeon.
/// It extends Stage with the lifecycle hooks that the open-world stage machinery calls.
class OpenWorldStageBase : public Stage {
public:
    ~OpenWorldStageBase() override = default;

    /// Runs right after init() has loaded the stage; @a receiver is the receiver that must be
    /// enabled once the stage is ready. @a source is unused.
    virtual void postInit(StageReceiver* receiver, StageReceiver* source) = 0;
    virtual void preCalc() = 0;
    virtual void calc() = 0;
    virtual void postCalc() = 0;
    virtual void unload() = 0;
    /// Whether the stage is done unloading.
    virtual bool unloadOk() = 0;
    virtual void initForStageGen() = 0;
    /// Called at the end of unload() to release the resources that must outlive the stage.
    virtual void onGameOverMaybe() = 0;
};

/// Message transceiver embedded at the start of an OpenWorldStage. It owns the state machine and
/// the adapter that receives messages for the stage.
class OpenWorldStageTransceiver : public ksys::MessageTransceiverBase,
                                  public ksys::frm::MessageReceivingStateMachine<OpenWorldStage> {
public:
    explicit OpenWorldStageTransceiver(OpenWorldStage* owner)
        : ksys::frm::MessageReceivingStateMachine<OpenWorldStage>(owner),
          mAdapter(static_cast<ksys::MessageReceiver*>(this)) {
        registerReceiver(mAdapter);
    }
    ~OpenWorldStageTransceiver() override { deregisterReceiver(mAdapter); }

    ksys::MessageReceiverEx* getReceiver() override { return &mAdapter; }

    bool sendMessage(const ksys::MesTransceiverId& dest, const ksys::MessageType& type,
                     void* user_data, bool ack) override;
    bool sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest,
                                       const ksys::MessageType& type, void* user_data,
                                       bool ack) override;
    bool sendMessage(ksys::IMessageBroker& broker, const ksys::MessageType& type, void* user_data,
                     bool ack) override;
    bool sendMessageOnProcessingThread(ksys::IMessageBroker& broker, const ksys::MessageType& type,
                                       void* user_data, bool ack) override;

private:
    ksys::MessageReceiverAdapter mAdapter;  // 0x90
};
KSYS_CHECK_SIZE_NX150(OpenWorldStageTransceiver, 0xc8);

/// The stage that runs the open world of the main field.
class OpenWorldStage : public ksys::map::MapProperties,
                       public OpenWorldStageBase,
                       public OpenWorldStageTransceiver {
    SEAD_RTTI_OVERRIDE(OpenWorldStage, MapProperties)
public:
    OpenWorldStage();
    ~OpenWorldStage() override;

    // MapProperties
    void getMapType(sead::BufferedSafeString& map_type) const override;
    bool getMapFileNameForPlayerPos(sead::BufferedSafeString& out) const override;
    bool getMapFileName(sead::BufferedSafeString& out, s32 column, s32 row) const override;
    void getMapSquareFromString(s32* column, s32* row, sead::SafeString& str) const override;

    // OpenWorldStageBase
    s32 getStageType() const override { return 0; }
    bool init(StageArg* arg) override;
    void postInit(StageReceiver* receiver, StageReceiver* source) override;
    void preCalc() override;
    void calc() override;
    void postCalc() override;
    void unload() override;
    bool unloadOk() override { return true; }
    void initForStageGen() override;
    void onGameOverMaybe() override;

    /// Whether the field is currently running its own state. The open-world stage never is.
    bool isFieldActive() const { return false; }
    /// Hook called after an open-world field state has been left.
    void onFieldCalcEnd() {}

    // Field state callbacks; passed to the "::StateID_Field" state.
    void fieldEnter();
    void fieldRun() {}
    void fieldLeave() {}
    bool fieldReceiveMessage(const ksys::Message& message);

private:
    /* 0x0d8 */ sead::Heap* mStageHeap = nullptr;
    /* 0x0e0 */ ksys::act::Actor* mPlayer = nullptr;
    /* 0x0e8 */ ksys::FixedDrawMethodList<1> mDrawMethodList;
    /* 0x170 */ u8 _170[0x8];
    /* 0x178 */ void* mEnvArchive = nullptr;
    /* 0x180 */ s32 mNumSomething = 0;
    /* 0x188 */ void* mSomething = nullptr;
    /* 0x190 */ ksys::phys::RigidBodyDividedMeshShapeMgr* mRigidBodyDividedMeshShapeMgr = nullptr;
    /* 0x198 */ ksys::phys::RigidBodyDividedMeshShapeMgr* mRigidBodyDividedMeshShapeMgr2 = nullptr;
    /* 0x1a0 */ sead::FixedSafeString<32> mMapType;
    /* 0x1d8 */ void* mLookAtCamera = nullptr;
    /* 0x1e0 */ s8 mFieldStateMaybe = -1;
    /* 0x1e8 */ ksys::frm::DebugStatus mDebugStatus;
    /* 0x2f8 */ ksys::StringBoard mStringBoard;
    /* 0x300 */ uking::DebugBoardBroker2TransceiverRef mDebugBoardBroker2Ref;
};
KSYS_CHECK_SIZE_NX150(OpenWorldStage, 0x310);

}  // namespace uking
