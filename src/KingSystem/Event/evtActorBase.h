#pragma once

#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "KingSystem/ActorSystem/actBaseProcHandle.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace sead {
class Heap;
}

namespace ksys::evt {

class ActorBinding;

/// Base class for the actors that belong to an event.
///
/// Only the parts that are needed by the actor manager are modelled so far.
class ActorBase {
    SEAD_RTTI_BASE(ActorBase)

public:
    ActorBase(const ActorBinding* binding, void* arg, sead::Heap* heap);
    virtual ~ActorBase();

    const sead::SafeString& getActorName() const { return mName; }
    const sead::SafeString& getActorSubName() const { return mSubName; }
    const act::BaseProcLink& getProcLink() const { return mProcLink; }

    virtual bool m4();
    virtual void m5(bool, bool);
    virtual bool m6();
    virtual void m7(bool, bool);
    virtual void m8();
    virtual void play();

private:
    act::BaseProcLink mProcLink;         // 0x08
    act::BaseProcHandle mProcHandle;     // 0x18
    sead::FixedSafeString<64> mName;     // 0x28
    sead::FixedSafeString<64> mSubName;  // 0x80
    u8 _d8[0x38];                        // 0xd8
};

}  // namespace ksys::evt
