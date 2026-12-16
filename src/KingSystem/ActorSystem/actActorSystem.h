#pragma once

#include <heap/seadDisposer.h>
#include <math/seadVector.h>
#include <prim/seadSafeString.h>

namespace uking::act {
class IPlayer;
}  // namespace uking::act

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

    Actor* getPlayer();
    bool getPlayer(ActorLinkConstDataAccess* accessor);
    bool getPlayerPosition(sead::Vector3f* pos);

    bool getAutoPlacementActorPos(const sead::SafeString& name, sead::Vector3f* pos) const;

    sead::Heap* getEmergencyHeap() const { return mEmergencyHeap; }
    const sead::Vector3f& getPlayerPos() const { return mPlayerPos; }
    uking::act::IPlayer* getPlayerIPlayer() const { return mPlayer; }

    u8& getEventFlags() { return mEventFlags; }

    void setAutoPlacementCallbacks(void* invoker3, void* get_pos, void* pre_calc) {
        mAutoPlacementInvoker3 = invoker3;
        mAutoPlacementGetPos = get_pos;
        mAutoPlacementPreCalc = pre_calc;
    }

    /// Invokes the registered auto placement callback.
    void invokeAutoPlacementMgrInvoker3();
    /// Invokes the registered radar manager callback.
    void invokeRadarMgrInvoker();

private:
    u8 temp_0x20[0xa0];              // 0x20
    ::uking::act::IPlayer* mPlayer;  // 0xc0
    u8 _c8[0x8];                     // 0xc8
    sead::Heap* mEmergencyHeap;
    sead::Vector3f mPlayerPos;
    u8 _e4[0x13b - 0xe4];  // 0xe4
    u8 mEventFlags = 0;    // 0x13b
    u8 _13c[0x280 - 0x13c];
    void* mAutoPlacementInvoker3 = nullptr;  // 0x280
    void* _288 = nullptr;                    // 0x288
    void* mAutoPlacementGetPos = nullptr;    // 0x290
    void* mAutoPlacementPreCalc = nullptr;   // 0x298
};

}  // namespace ksys::act
