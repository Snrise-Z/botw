#pragma once

#include <basis/seadTypes.h>
#include <container/seadBuffer.h>
#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Resource/resHandle.h"
#include "KingSystem/Sound/sndResourceList.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace al {
class ByamlIter;
}

namespace ksys::xlink {
class ActorEffects;
}

namespace ksys::evt {

class Event;

/// Holds the ELink and SLink user instances and their resources for an event.
class EventXlinkInfo {
public:
    /// An actor to spawn as part of the ELink/SLink setup.
    struct ActorInfo {
        /* 0x00 */ sead::SafeString mName;
        /* 0x10 */ sead::SafeString mInstance;
        /* 0x20 */ sead::SafeString mKey;
    };

    EventXlinkInfo();
    virtual ~EventXlinkInfo();

    void init(bool flag, const al::ByamlIter* byaml, sead::Heap* heap, res::Handle* pack);
    bool finishLoad(bool check_only);

    /// Acquires the XLink effects of the event's process, or returns nullptr if there is none.
    xlink::ActorEffects* getXLink() const;
    void joinEvent(Event* event);
    void leaveEvent();

    bool isSoundHidden(const sead::SafeString& actor_name, const sead::SafeString& key) const;
    const sead::SafeString& getEffectActorName(s32 index) const;
    const sead::SafeString& getEffectActorInstance(s32 index) const;
    const sead::SafeString& getEffectActorKey(s32 index) const;

private:
    bool createProc();
    bool shouldHideElectricCannons(const sead::SafeString& event_name,
                                   const sead::SafeString& entry_point) const;

    /* 0x08 */ act::BaseProcHandle mProcHandle;
    /* 0x18 */ act::BaseProcLink mProcLink;
    /* 0x28 */ sead::Buffer<ActorInfo> mEffectActors;
    /* 0x38 */ sead::Buffer<ActorInfo> mSoundActors;
    /* 0x48 */ sead::FixedSafeString<64> mSLinkName;
    /* 0xa0 */ snd::ResourceList mResourceList;
    /* 0xc0 */ bool mBarsLoadPending = false;
    /* 0xc8 */ sead::FixedSafeString<64> mELinkName;
    /* 0x120 */ res::Handle mHandle;
    /* 0x170 */ bool mEsetlistLoading = false;
    /* 0x178 */ sead::Heap* mHeap = nullptr;
    /* 0x180 */ bool mFlag180 = false;
    /* 0x181 */ bool mLoadRequested = false;
    /* 0x182 */ bool mProcCreated = false;
};
KSYS_CHECK_SIZE_NX150(EventXlinkInfo, 0x188);

}  // namespace ksys::evt
