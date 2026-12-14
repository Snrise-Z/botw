#pragma once

#include <container/seadPtrArray.h>
#include <heap/seadDisposer.h>
#include <prim/seadSafeString.h>

#include "Game/Actor/Area/AreaLocationInfo.h"
#include "Game/Actor/Area/MessageReceiverAreaInOut.h"
#include "Game/Actor/Area/MessageReceiverAreaLocation.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys {
class Message;
struct MesTransceiverId;
}  // namespace ksys

namespace uking {

/// FIXME: Unknown base 2. An empty interface that AreaLocationMgr is derived from.
class AreaLocationMgr_UnknownBase2 {
public:
    virtual ~AreaLocationMgr_UnknownBase2() = default;
};

/// Manages the named locations and areas the player is currently in.
class AreaLocationMgr : public ksys::ActorMessageTransceiver::IHandler,
                        public AreaLocationMgr_UnknownBase2 {
public:
    AreaLocationMgr();
    virtual ~AreaLocationMgr();

    void init(sead::Heap* heap);

    /// Returns the id of the message receiver that handles area enter/leave messages.
    ksys::MesTransceiverId* getMessageTransceiverId() const { return mTransceiver.getId(); }

    SEAD_SINGLETON_DISPOSER(AreaLocationMgr)

public:
    /// The name of the location the player is currently in.
    sead::FixedSafeString<256> mCurrentLocationName;  // 0x38
    /// Priority and type of the current location, copied from its entry.
    s32 mCurrentLocationPriority = -1;             // 0x150
    s32 mCurrentLocationType = -1;                 // 0x154
    ksys::act::BaseProcLink mCurrentLocationLink;  // 0x158
    /// Bit mask of the types of the active locations.
    s32 mLocationTypeFlags = 0;  // 0x168
    /// Bit mask of the types of the active areas.
    s32 mAreaTypeFlags = 0;  // 0x16c

    /* 0x170 */ ksys::ActorMessageTransceiver mTransceiver;
    /* 0x1c8 */ MessageReceiverAreaLocation mLocationReceiver;
    /* 0x340 */ MessageReceiverAreaInOut mAreaInOutReceiver;
    /* 0x3a0 */ AreaLocationInfo mLocationEntries[10];
    /* 0xf80 */ sead::FixedPtrArray<AreaLocationInfo, 10> mActiveLocations;
    /* 0xfe0 */ sead::FixedPtrArray<AreaLocationInfo, 10> mFreeLocations;
    /* 0x1040 */ AreaEntryArray mAreaEntries;
    /* 0x11c0 */ sead::FixedPtrArray<AreaEntry, 16> mActiveAreas;
    /* 0x1250 */ sead::FixedPtrArray<AreaEntry, 16> mFreeAreas;
    /* 0x12e0 */ bool mLocationsChanged = false;
    /* 0x12e1 */ bool mAreasChanged;
    /// Whether the current location was taken from the stage info instead of the saved location.
    /* 0x12e2 */ bool mUsingStageInfo;
    /// Whether one of the active locations is MaronSpring.
    /* 0x12e3 */ bool mIsInMaronSpring;

private:
    int handleMessage(const ksys::Message& message) override;

    /// Registers a location that the player entered.
    void addLocation(const AreaLocationInfo& info);
    /// Removes the location that the player left.
    void removeLocation(const AreaLocationInfo& info);
    /// Removes the area that an actor left.
    void removeArea(const action::MessageSenderPlayerAreaInOut::MessageData& data);

    /// Re-initializes the manager from the saved location name or the current stage.
    void initCurrentLocation();
    /// Recomputes the active locations' death and the current location every frame.
    void postCalc();
    /// Removes the entries whose proc is gone and returns whether anything was removed.
    bool removeDeadLocations();
    /// Removes the areas whose proc is gone and returns whether anything was removed.
    bool removeDeadAreas();
    /// Selects the active location with the highest priority and makes it the current location.
    void updateCurrentLocationName();
};
KSYS_CHECK_SIZE_NX150(AreaLocationMgr, 0x12e8);

}  // namespace uking
