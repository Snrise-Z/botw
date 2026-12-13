#pragma once

#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "Game/Event/EventMgrDefaultEquipment.h"
#include "KingSystem/Game/gameSpeakerInfo.h"
#include "KingSystem/System/DebugBoardBroker1TransceiverRef.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Thread/MessageTransceiverTxOnly.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace ksys::evt {
class OrderParam;
}  // namespace ksys::evt

namespace uking::act {
class PlayerBase;
}  // namespace uking::act

namespace uking::event {

/// Manages the events that are currently active and the state they put the game in
/// (player equipment, controller input, speakers, ...).
class EventMgr : public ksys::ActorMessageTransceiver::IHandler {
    EventMgr();
    virtual ~EventMgr();

    SEAD_SINGLETON_DISPOSER(EventMgr)

public:
    /// Initialises the transceivers and the event system's actor factory.
    void init(sead::Heap* heap);

    /// Updates the speaker and the controller state, then refreshes the UI menu state.
    void calc();

    /// Applies the controller enable state that the currently active events requested.
    void applyEventNestingControlState();

    /// If @a actor is a cook result actor, sets its cooked item from @a param.
    void setCookResultItemFromOrderParam(ksys::act::Actor* actor,
                                         const ksys::evt::OrderParam* param);

    /// Requests the creation of the player equipment that the event parameters @a param ask for.
    bool requestCreatePlayerEquipmentForEvent(const ksys::evt::OrderParam* param);

    /// Requests the creation of @a name as the player's shield for the active event.
    bool requestCreatePlayerShieldForEvent(const sead::SafeString& name);

    /// Requests the creation of @a name as the player's weapon for the active event.
    bool requestCreatePlayerWeaponForEvent(const sead::SafeString& name);

    /// Disables the Sheikah slate pad if the event parameters @a param ask for it.
    void applyDisableSheikPadParam(const ksys::evt::OrderParam* param);

    /// Equips the player with the equipment that was created for the active event.
    bool equipCreatedPlayerEquipmentForEvent(const ksys::evt::OrderParam* param);

    /// Returns the name of the player equipment @a name should be changed to for the active event.
    const char* getPlayerEquipmentNameToChange(const ksys::evt::OrderParam* param,
                                               const sead::SafeString& name);

private:
    int handleMessage(const ksys::Message& message) override;
    void handleAck(const ksys::MessageAck& ack) override;

    u16 _30 = 0;                                                                           // 0x30
    bool mEventNestingControlState = false;                                                // 0x32
    s32 mEnableControllerEventCount = 0;                                                   // 0x34
    s32 mDisableControllerEventCount = 0;                                                  // 0x38
    bool mRequestEnableState[9] = {true, true, true, true, true, true, true, true, true};  // 0x3c
    bool mControllerEnabledState[9] = {true, true, true, true, true,
                                       true, true, true, true};  // 0x45
    s32 mNestingLevel = 0;                                       // 0x50
    uking::DebugBoardBroker1TransceiverRef mDebugBoardRef;       // 0x58
    ksys::ActorMessageTransceiver mTransceiver;                  // 0x68
    ksys::game::SpeakerInfo mSpeakerInfo;                        // 0xc0
    ksys::MessageTransceiverTxOnly* mTxOnly = nullptr;           // 0x130
    u32 _138 = 0;                                                // 0x138
    u32 _13c = 0;                                                // 0x13c
    u32 mEventResourceLoading = 0;                               // 0x140
    u32 _144 = 0;                                                // 0x144
};
KSYS_CHECK_SIZE_NX150(EventMgr, 0x148);

}  // namespace uking::event
