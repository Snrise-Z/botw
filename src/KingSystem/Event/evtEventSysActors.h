#pragma once

#include <basis/seadTypes.h>
#include <hostio/seadHostIONode.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

class EventSysActors {
public:
    EventSysActors();
    void loadEventSystemActors(sead::Heap* heap);
    bool finishedLoading();

    /// Returns the event system actor for the current thread, or nullptr if there is none.
    act::Actor* getActor();

    // Mirrors the virtual functions of ksys::GameConfig, whose polymorphic interface is not
    // modelled in GameConfig.h yet. The slot order matches the original vtable.
    struct GameConfigVirtuals {
        virtual sead::hostio::Reflexible::NodeClassType getNodeClassType() const;
        virtual ~GameConfigVirtuals();
        virtual sead::SafeString getSettingFilePath() const;
        virtual sead::SafeString getConfigFilePath() const;
        virtual sead::SafeString getSystemConfigFilePath() const;
        virtual s32 returnTrue();
    };

    // A BaseProc handle paired with the flag that tracks whether it has been acquired yet.
    struct ActorHandle {
        bool ready();

        act::BaseProcLink mProcLink;      // 0x00
        act::BaseProcHandle mProcHandle;  // 0x10
        bool mReady = false;              // 0x20
        u8 _21 = 0;                       // 0x21
    };
    KSYS_CHECK_SIZE_NX150(ActorHandle, 0x28);

    // Actors that are created together under a single actor tag.
    struct ActorGroup {
        ActorHandle mHandles[4];  // 0x00
        sead::SafeString mTag;    // 0xa0
    };
    KSYS_CHECK_SIZE_NX150(ActorGroup, 0xb0);

    // Fixed list of tagged actor groups.
    struct ActorGroupArray {
        ActorGroupArray();

        ActorGroup mGroups[3];  // 0x00
    };
    KSYS_CHECK_SIZE_NX150(ActorGroupArray, 0x210);

private:
    ActorHandle mEventSystemActorHandles[3];  // 0x00
    ActorGroupArray mGroupArray;              // 0x78
};
KSYS_CHECK_SIZE_NX150(EventSysActors, 0x288);

}  // namespace ksys::evt
