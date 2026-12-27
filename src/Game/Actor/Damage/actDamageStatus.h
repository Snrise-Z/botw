#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace sead {
class Heap;
}

namespace ksys {
class Message;
namespace act {
class Actor;
}
namespace res {
class DamageParam;
}
}  // namespace ksys

namespace uking::act {

/// Returns whether the actor's general parameter list has any status damage parameters.
/// The body (0x71006e8644) has not been decompiled yet; only its signature is known.
bool hasAnyStatusDamageParam(ksys::act::Actor* actor);

/// Tracks the damage states affecting an actor.
class DamageStatus {
    SEAD_RTTI_BASE(DamageStatus)
public:
    virtual ~DamageStatus();

    /// Called by the owning actor right after it has created the status, so that the status can
    /// allocate from @a heap whatever it needs before use. The implementations only report success.
    virtual bool init(sead::Heap* heap);     // 0x20
    virtual void reset();                    // 0x28
    virtual void update();                   // 0x30
    virtual void updateFromActor();          // 0x38
    virtual bool receiveMessage(const ksys::Message& message);  // 0x40
    virtual bool isStatusUpdateSuspended();  // 0x48
    virtual void updateStatus();             // 0x50
    virtual void setChemicalImmune(bool immune);  // 0x58
    virtual void startStatus(s32 status);         // 0x60
    virtual void endStatus(s32 status);           // 0x68

protected:
    struct DamageRequest {
        s32 status{};
        s32 damage{};
        u32 attackAttr{};
        u32 causeFlags{};
        s32 attackInfoIndex = -1;
    };

    const ksys::res::DamageParam* getDamageParam() const;
    void requestDamage(const DamageRequest& request);
};

}  // namespace uking::act
