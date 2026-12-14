#pragma once

#include "Game/Actor/Action/actionChildActorLink.h"
#include "Game/Actor/Action/actionMessageSenderAlwaysResetAtSystemReset.h"
#include "Game/Actor/Action/actionMessageSenderGiveUpPosOnNavMesh.h"
#include "Game/Actor/Action/actionMessageSenderNoAvoidDanger.h"
#include "Game/Actor/Action/actionMessageSenderNoRoamReturn.h"
#include "Game/Actor/Action/actionMessageSenderNoSleepSchedule.h"
#include "Game/Actor/Action/actionMessageSenderOnBoardMaybe.h"
#include "Game/Actor/Action/actionMessageSenderSetActorFlag13Maybe.h"
#include "Game/Actor/Action/actionMessageSenderSetParentActor.h"
#include "Game/Actor/Action/actionMessageSenderUnsetParentActor.h"
#include "Game/Actor/System/actObjBoardWoodTriangleUserTag.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

/// The user data of the message that reports whether an actor is standing on the board.
struct ActorOnBoardMessage {
    /* 0x00 */ u32 mMessageKind;  // 1 for this notification
    /* 0x04 */ u32 _4;
    /* 0x08 */ bool mOnBoard;
};

class ObjBoardWoodTriangle01 : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(ObjBoardWoodTriangle01, ksys::act::ai::Action)
public:
    explicit ObjBoardWoodTriangle01(const InitArg& arg);
    ~ObjBoardWoodTriangle01() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;

private:
    /// Updates the links to the actors that are standing on the board from the actors that are
    /// currently detected in the board's "LodArea" body.
    void updateChildActorLinks();

    /// Sends the messages that configure the link for the actor referenced by @a link.
    /// @param attach whether the actor is (still) on the board.
    /// @param is_enemy whether the actor is an enemy (which does not receive on-board messages).
    void sendChildActorLinkMessages(ksys::act::BaseProcLink* link, bool attach, bool is_enemy);

    // 0x20: links to the enemies that are standing on the board.
    LinkPool<ksys::act::BaseProcLink, 4> mEnemyLinks;
    // 0xa0: links to the other actors that are standing on the board.
    LinkPool<ChildActorLink, 16> mChildActorLinks;

    // 0x2c0
    MessageSenderSetParentActor mSetParentActor;
    // 0x2f0
    MessageSenderUnsetParentActor mUnsetParentActor;
    // 0x308
    MessageSenderSetActorFlag13Maybe mSetActorFlag13Maybe;
    // 0x320
    MessageSenderOnBoardMaybe mOnBoardSender;
    // 0x340
    MessageSenderOnBoardMaybe mOnBoardSender2;
    // 0x360
    MessageSenderNoRoamReturn mNoRoamReturnSender;
    // 0x380
    MessageSenderNoSleepSchedule mNoSleepScheduleSender;
    // 0x3a0
    MessageSenderNoAvoidDanger mNoAvoidDangerSender;
    // 0x3c0
    MessageSenderGiveUpPosOnNavMesh mGiveUpPosOnNavMeshSender;
    // 0x3e0
    MessageSenderAlwaysResetAtSystemReset mAlwaysResetAtSystemResetSender;

    // 0x3f8: buoyancy that was saved from the board's chemical object when the action started.
    f32 mSavedBuoyancy = 0;
    // 0x400
    uking::act::ObjBoardWoodTriangleUserTag mUserTag;
    // 0x460: whether the chemical object's buoyancy has been restored.
    bool mBuoyancyRestored = false;
};

/// Collects the actors that are detected in @a self's board's "LodArea" body into @a out.
void collectLodAreaChildActors(ObjBoardWoodTriangle01* self, LinkPool<ChildActorLink, 16>& out);

}  // namespace uking::action
