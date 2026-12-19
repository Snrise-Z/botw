#pragma once

#include <basis/seadTypes.h>
#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <thread/seadCriticalSection.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {
class EventFlow;
}

namespace uking::ui {

/// The state backing the dungeon map (the map screen shown inside Divine Beasts and DLC
/// dungeons). It owns the per-floor entry arrays and the actor links shown on the map.
class DungeonMapState {
    SEAD_SINGLETON_DISPOSER(DungeonMapState)
    DungeonMapState() = default;

public:
    /// An actor entry shown on the dungeon map.
    struct FloorEntry {
        virtual ~FloorEntry() {
            if (mProcLink.hasProc())
                mProcLink.reset();
        }

        /// Which kind of floor the entry belongs to. Regular dungeon floors use the values 2..4.
        u32 mType = 0;  // 0x08

        u8 _0c[0x0c];                       // 0x0c
        ksys::act::BaseProcLink mProcLink;  // 0x18
        u8 _28[0x30];                       // 0x28
    };
    KSYS_CHECK_SIZE_NX150(FloorEntry, 0x58);

    /// The ten entries that make up a single dungeon floor.
    struct FloorEntryArray {
        ~FloorEntryArray();

        FloorEntry mEntries[10];  // 0x00
    };
    KSYS_CHECK_SIZE_NX150(FloorEntryArray, 0x370);

    /// Links an actor placed on the dungeon map.
    struct ActorLink {
        virtual ~ActorLink() = default;

        u8 _08[0x20];                       // 0x08
        ksys::act::BaseProcLink mProcLink;  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(ActorLink, 0x38);

    /// Info used to register an actor belonging to a field body group.
    struct ActorInfo {
        sead::Vector3f mPos;       // 0x00
        sead::Vector3f mRot;       // 0x0c
        sead::Vector3f mField18;   // 0x18
        u8 mField24;               // 0x24
        u8 _25[3];                 // 0x25
        ksys::act::Actor* mActor;  // 0x28
    };
    KSYS_CHECK_SIZE_NX150(ActorInfo, 0x30);

    /// Data describing the floor entry of an actor that is shown on the dungeon map.
    struct FloorEntryInfo {
        s32 mType;                       // 0x00
        s32 mIndex;                      // 0x04
        sead::Vector3f mHomePos;         // 0x08
        sead::Vector3f mTransformedPos;  // 0x14
        bool mIsWaitRevival;             // 0x20
        ksys::act::Actor* mActor;        // 0x28
    };
    KSYS_CHECK_SIZE_NX150(FloorEntryInfo, 0x30);

    /// An actor that makes up part of a field body group.
    struct FieldBodyGroupActor {
        virtual ~FieldBodyGroupActor() = default;

        /// Copies the actor data in @a info into this entry.
        [[gnu::noinline]] void assign(const ActorInfo& info);

        sead::Vector3f mField08;            // 0x08
        sead::Vector3f mField14;            // 0x14
        sead::Vector3f mPos;                // 0x20
        u8 mField2c;                        // 0x2c
        u8 _2d[3];                          // 0x2d
        ksys::act::BaseProcLink mProcLink;  // 0x30
        u8 mIsValid = false;                // 0x40
        u8 _41[7];                          // 0x41
    };
    KSYS_CHECK_SIZE_NX150(FieldBodyGroupActor, 0x48);

    /// Camera and rotation state for the dungeon map.
    struct Camera {
        virtual ~Camera() = default;

        u8 _08[0x50];  // 0x08
    };
    KSYS_CHECK_SIZE_NX150(Camera, 0x58);

    virtual ~DungeonMapState();

    /// Initialises the per-floor entry types and the state for @a selected_floor.
    void initEntryRegions(s32 selected_floor);

    /// Clears the floor entries and unloads the demo event flow if one is loaded.
    void clearFloorEntriesAndUnloadDemoFlow();

    /// Registers @a info's actor with its field body group.
    void addFieldBodyGroupActor(const ActorInfo& info);

    /// Returns the entry for @a floor and @a entry, clamping the indices if needed.
    FloorEntry* getFloorEntry(s32 floor, s32 entry);

private:
    FloorEntry mEntryA;                              // 0x28
    u64 _80;                                         // 0x80
    u64 _88;                                         // 0x88
    FloorEntry mEntryB;                              // 0x90
    FloorEntryArray mFloorEntries[3];                // 0xe8
    s32 mFloorCount;                                 // 0xb38
    s32 mSelectedFloor;                              // 0xb3c
    u64 _b40;                                        // 0xb40
    u64 _b48;                                        // 0xb48
    u64 _b50;                                        // 0xb50
    s32 mSelectedFloorRotation[3];                   // 0xb58
    s32 mFloorNumber0;                               // 0xb64
    s32 mFloorNumber1;                               // 0xb68
    s32 mFloorNumber2;                               // 0xb6c
    s32 mFloorNumber3;                               // 0xb70
    s32 mFloorNumber4;                               // 0xb74
    ActorLink mActorLinks[3];                        // 0xb78
    sead::CriticalSection mCriticalSection;          // 0xc20
    FieldBodyGroupActor mFieldBodyGroupActors[3];    // 0xc60
    u8 mAngleInitFlags[3];                           // 0xd38
    u8 _d3b;                                         // 0xd3b
    f32 mInitialAngles[3];                           // 0xd3c
    s32 mAngleValues0[3];                            // 0xd48
    s32 mAngleValues1[3];                            // 0xd54
    s32 mGearDirectionState;                         // 0xd60
    s32 mGearDirection;                              // 0xd64
    ksys::evt::EventFlow* mDemoEventFlow = nullptr;  // 0xd68
    Camera mCamera;                                  // 0xd70
};
KSYS_CHECK_SIZE_NX150(DungeonMapState, 0xdc8);

/// Registers @a info as a floor entry of the dungeon map. Does nothing if the dungeon map state
/// has not been created.
void registerDungeonMapFloorEntry(const DungeonMapState::FloorEntryInfo& info);

/// Clears the entries of every floor.
void clearDungeonMapFloorEntries(DungeonMapState* state);

/// Creates the dungeon map state singleton.
void createDungeonMapStateInstanceMaybe(sead::Heap* heap);

/// Initialises the per-floor entry type tables.
void initDungeonMapFloorEntryTypesMaybe();

}  // namespace uking::ui
