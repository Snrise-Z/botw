#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtCallArg.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

/// Holds the BaseProc link that belongs to an event, along with a snapshot of the event's
/// metadata so that the link can be restored at a later point in time.
class BaseProcLinkForEvent {
public:
    BaseProcLinkForEvent();
    BaseProcLinkForEvent(const Metadata& metadata, act::Actor* actor);
    BaseProcLinkForEvent(const CallArg& arg);
    virtual ~BaseProcLinkForEvent() = default;

    void init(const CallArg& arg);
    /// Sets up the link from the event's metadata and from the actor that starts the event.
    void initWithEvent(act::Actor* actor, const Metadata* metadata);
    void assign(const BaseProcLinkForEvent& other);
    act::Actor* acquireActor() const;

    const act::BaseProcLink& getLink() const { return mLink; }
    const Metadata& getMetadata() const { return mMetadata; }

    void reset();

private:
    bool mIsValid;               // 0x08
    act::BaseProcLink mLink;     // 0x10
    Metadata mMetadata;          // 0x20
    bool mIsSkipStartInterval;   // 0x178
    bool mIsDemoEvent;           // 0x179
    void* mUserData;             // 0x180
    bool mIsAsync;               // 0x188
    sead::Matrix34f mTransform;  // 0x18c
    bool mIsForceStart;          // 0x1bc

    friend class Manager;
    friend class ResidentEvent;
};
KSYS_CHECK_SIZE_NX150(BaseProcLinkForEvent, 0x1c0);

}  // namespace ksys::evt
