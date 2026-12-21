#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <thread/seadAtomic.h>
#include <thread/seadDelegateThread.h>
#include <thread/seadThread.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
class BaseProc;
}  // namespace ksys::act

namespace ksys::map {
class Object;
}  // namespace ksys::map

namespace uking {

struct PlacementGroup;

/// Returns whether the radar search (the Sheikah Sensor) should skip @a object.
bool radarMgrShouldSkipObject(ksys::map::Object* object, bool flag);

/// Manager for the Sheikah Sensor / radar search.
class RadarMgr {
    RadarMgr() = default;
    SEAD_SINGLETON_DISPOSER(RadarMgr)

public:
    virtual ~RadarMgr();

    void threadFn(sead::Thread* thread, sead::MessageQueue::Element msg);
    bool invoked2(s32 cmd);
    void invoked3(void* range_start, void* range_end);

    /// Starts the radar search thread. Returns whether the thread was created.
    bool init(sead::Heap* heap);
    /// Stops and destroys the radar search thread.
    void stopThread();

    /// Updates the radar search. Should be called every frame.
    void calc();
    /// Sets the name of the actor the Sheikah Sensor should search for.
    void setSearchTargetName(const sead::SafeString& name);

    /// Returns whether the radar search is currently paused.
    bool isPaused() const;
    /// Returns whether a radar search target name has been assigned.
    bool hasSearchTarget() const { return mHasSearchTarget; }
    /// Returns whether the current search target differs from the previous one.
    bool isTargetChanged() const { return mTargetChanged; }
    /// Returns the position of the current radar search target.
    const sead::Vector3f& getSearchPos() const { return mSearchPos; }

private:
    /// Searches the active actors for the closest one matching the target name and stores it as
    /// the current search target.
    void searchTargetActor();
    /// Recomputes the direction and distance from the player to the current search target and,
    /// when @a moved is set, whether that target differs from the previous one.
    void updateTargetInfo(bool moved);

    f32 threadFnCmd1();
    void threadFnCmd2ReviveRandom();

    /// Returns whether @a object is a dungeon entrance and writes its position to @a out.
    bool isDungeonEntrance(ksys::map::Object* object, const sead::SafeString& name,
                           sead::Vector3f* out);
    /// Returns whether @a name belongs to the same group as the radar search target name.
    bool isSameGroupAsTargetName(ksys::map::Object* object, const sead::SafeString& name,
                                 sead::Vector3f* out);

    sead::DelegateThread* mThread = nullptr;  // 0x28
    sead::Delegate2<RadarMgr, sead::Thread*, sead::MessageQueue::Element> mThreadDelegate{
        this, &RadarMgr::threadFn};
    /// Set while a search command is running or waiting to be sent to the search thread.
    bool mSearchQueued = true;  // 0x50
    /// Set while a search target is active.
    bool mSearching = false;  // 0x51
    /// Set by updateTargetInfo when the current target differs from the previous one.
    bool mTargetChanged;  // 0x52
    /// Ids of the placement groups a spawnable target may be picked from.
    u8 mGroupId = 0xff;     // 0x53
    u8 mGroupSubId = 0xff;  // 0x54
    /// Set while a revival command is waiting to be sent to the search thread.
    volatile bool mReviveQueued = true;  // 0x55
    /// Current/next revival grid cell: column, row and their sub indices.
    s8 mReviveGridPos[4] = {};                            // 0x56
    bool mHasSearchTarget = false;                        // 0x5a
    u8 _5b = 0;                                           // 0x5b
    sead::Atomic<s32> mPauseCount{};                      // 0x5c
    sead::Vector3f mPlayerPos{0, 0, 0};                   // 0x60
    sead::Vector3f mSearchPos{0, 0, 0};                   // 0x6c
    sead::Vector3f mSearchDir{0, 0, 1};                   // 0x78
    sead::Vector3f mTargetDir{0, 0, 1};                   // 0x84
    sead::Vector3f mTargetFallbackPos{0, 0, 0};           // 0x90
    f32 mTargetDistance = -1.0f;                          // 0x9c
    ksys::map::Object* mTargetObject = nullptr;           // 0xa0
    sead::Vector3f mTargetObjectPos{0, 0, 0};             // 0xa8
    sead::Vector3f mTargetObjectRot{0, 0, 0};             // 0xb4
    ksys::act::BaseProcLink mTargetProc;                  // 0xc0
    ksys::act::Actor* mTargetProcPtr = nullptr;           // 0xd0
    ksys::map::Object* mPrevTargetObject = nullptr;       // 0xd8
    ksys::map::Object* mPrevTargetActorObject = nullptr;  // 0xe0
    PlacementGroup* mPrevTargetEntry = nullptr;           // 0xe8
    PlacementGroup* mTargetEntry = nullptr;               // 0xf0
    sead::Vector3f mTargetEntryPos{0, 0, 0};              // 0xf8
    u32 _104;                                             // 0x104
    sead::FixedSafeString<64> mSearchTargetName;          // 0x108
    sead::FixedSafeString<64> mNextSearchTargetName;      // 0x160
    u32 mReviveTimer = 0;                                 // 0x1b8
    u32 mSearchTimer = 0;                                 // 0x1bc
    sead::Delegate1R<RadarMgr, s32, bool> mInvoked2Delegate{this, &RadarMgr::invoked2};
    sead::Delegate2<RadarMgr, void*, void*> mInvoked3Delegate{this, &RadarMgr::invoked3};
};
KSYS_CHECK_SIZE_NX150(RadarMgr, 0x200);

}  // namespace uking
