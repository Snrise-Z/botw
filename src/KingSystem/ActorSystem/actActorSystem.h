#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace uking::act {
class IPlayer;
}  // namespace uking::act

namespace uking {
class RadarMgr;
class StasisMgrSecondaryBase;
}  // namespace uking

namespace ksys::act {

class Actor;
class ActorLinkConstDataAccess;
class BaseProcCreateTask;

/// Returns whether the scene should be frozen while the actor create task is running, and
/// writes the distance at which the actor should be loaded to the task.
bool needToFreezeSceneForActorCreate(BaseProcCreateTask* task, sead::Vector3f* pos);

// TODO: incomplete
class ActorSystem {
    SEAD_SINGLETON_DISPOSER(ActorSystem)
    ActorSystem();

public:
    void onBaseProcMgrCalc();
    void handleActorCreateFailure();
    void allocEmergencyHeap(sead::Heap* heap);

    Actor* getPlayer();
    bool getPlayer(ActorLinkConstDataAccess* accessor);
    bool getPlayerPosition(sead::Vector3f* pos);

    bool getAutoPlacementActorPos(const sead::SafeString& name, sead::Vector3f* pos) const;

    sead::Heap* getEmergencyHeap() const { return mEmergencyHeap; }
    const sead::Vector3f& getPlayerPos() const { return mPlayerPos; }
    uking::act::IPlayer* getPlayerIPlayer() const { return mPlayer; }
    /// Returns the stasis manager's secondary interface, which is registered by StasisMgr.
    uking::StasisMgrSecondaryBase* getStasisMgr() const { return mStasis; }

    u8& getEventFlags() { return mEventFlags; }

    void setAutoPlacementCallbacks(void* invoker3, void* get_pos, void* pre_calc) {
        mAutoPlacementInvoker3 = invoker3;
        mAutoPlacementGetPos = get_pos;
        mAutoPlacementPreCalc = pre_calc;
    }

    void setRadarMgrCallbacks(void* invoker, void* invoker3) {
        mRadarMgrInvoker = invoker;
        mRadarMgrInvoker3 = invoker3;
    }

    /// Submits the registered auto placement invoker as a worker support thread request.
    void submitReqCallAutoPlacementMgrFn();

    /// Invokes the registered auto placement callback.
    void invokeAutoPlacementMgrInvoker3();
    /// Invokes the registered radar manager callback.
    void invokeRadarMgrInvoker();
    /// Starts the registered auto placement callback and returns whether it finished.
    void callAutoPlacementInvoker3();
    /// Starts the registered radar manager callback.
    void callRadarMgrInvoker();
    /// Finishes the registered radar manager callback; returns true if there is none.
    bool a();
    /// Finishes the registered auto placement callback; returns true if there is none.
    bool __auto1();

    /// Enables or disables the mass renderer update for placement actors.
    void setMassRendererEnabled(bool enabled) { mMassRendererEnabled = enabled; }

private:
    u8 temp_0x20[0xa0];              // 0x20
    ::uking::act::IPlayer* mPlayer;  // 0xc0

    ::uking::StasisMgrSecondaryBase* mStasis;  // 0xc8
    sead::Heap* mEmergencyHeap;
    sead::Vector3f mPlayerPos;
    u8 _e4[0x13a - 0xe4];  // 0xe4
    /// Whether the mass renderer is updated for placement actors; cleared while a reset runs.
    bool mMassRendererEnabled = true;  // 0x13a
    u8 mEventFlags = 0;                // 0x13b
    u8 _13c[0x278 - 0x13c];
    void* mRadarMgrInvoker = nullptr;        // 0x278
    void* mAutoPlacementInvoker3 = nullptr;  // 0x280
    void* mRadarMgrInvoker3 = nullptr;       // 0x288
    void* mAutoPlacementGetPos = nullptr;    // 0x290
    void* mAutoPlacementPreCalc = nullptr;   // 0x298
};

}  // namespace ksys::act
