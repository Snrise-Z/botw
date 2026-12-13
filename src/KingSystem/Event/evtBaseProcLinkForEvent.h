#pragma once

#include <basis/seadTypes.h>
#include <math/seadMatrix.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtMetadata.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace ksys::evt {

/// Arguments used to set up an event's BaseProcLinkForEvent.
struct CallArg {
    sead::Matrix34f mTransform;  // 0x00
    u8 _30 = 0;                  // 0x30
    u8 _31 = 0;                  // 0x31
    u8 _32 = 0;                  // 0x32
    u8 _33 = 0;                  // 0x33
    const Metadata* mMetadata;   // 0x38
    void* _40;                   // 0x40
    act::Actor* mActor;          // 0x48
};

/// Holds the BaseProc link that belongs to an event, along with a snapshot of the event's
/// metadata so that the link can be restored at a later point in time.
class BaseProcLinkForEvent {
public:
    BaseProcLinkForEvent();
    BaseProcLinkForEvent(const Metadata& metadata, act::Actor* actor);
    BaseProcLinkForEvent(const CallArg& arg);
    virtual ~BaseProcLinkForEvent() = default;

    void init(const CallArg& arg);
    void assign(const BaseProcLinkForEvent& other);
    act::Actor* acquireActor() const;

    const act::BaseProcLink& getLink() const { return mLink; }
    const Metadata& getMetadata() const { return mMetadata; }

    void reset();

private:
    bool mIsValid;               // 0x08
    act::BaseProcLink mLink;     // 0x10
    Metadata mMetadata;          // 0x20
    u8 _178;                     // 0x178
    u8 _179;                     // 0x179
    void* _180;                  // 0x180
    u8 _188;                     // 0x188
    sead::Matrix34f mTransform;  // 0x18c
    u8 _1bc;                     // 0x1bc

    friend class ResidentEvent;
};
KSYS_CHECK_SIZE_NX150(BaseProcLinkForEvent, 0x1c0);

}  // namespace ksys::evt
