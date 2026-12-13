#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadMatrix.h>
#include <prim/seadPtrUtil.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Event/evtManager.h"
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
    BaseProcLinkForEvent(const Manager::CallArg& arg);
    virtual ~BaseProcLinkForEvent() = default;

    void init(const Manager::CallArg& arg);
    void assign(const BaseProcLinkForEvent& other);
    act::Actor* acquireActor() const;

    const act::BaseProcLink& getLink() const { return mLink; }
    const Metadata& getMetadata() const { return mMetadata; }

    void reset();

    /// The list node that PendingEventList keeps directly after this object.
    sead::ListNode* getListNode() {
        return static_cast<sead::ListNode*>(
            sead::PtrUtil::addOffset(this, sizeof(BaseProcLinkForEvent)));
    }

    /// Returns the event link whose list node is @a node.
    static BaseProcLinkForEvent* fromListNode(sead::ListNode* node) {
        return static_cast<BaseProcLinkForEvent*>(
            sead::PtrUtil::addOffset(node, -intptr_t(sizeof(BaseProcLinkForEvent))));
    }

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

    friend class Manager;
    friend class ResidentEvent;
};
KSYS_CHECK_SIZE_NX150(BaseProcLinkForEvent, 0x1c0);

}  // namespace ksys::evt
