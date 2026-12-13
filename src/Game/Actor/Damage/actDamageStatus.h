#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking::act {

/// Damage status of an actor. Only the virtuals needed to model the vtable and the members that
/// other decompiled code touches are declared.
class DamageStatus {
    SEAD_RTTI_BASE(DamageStatus)
public:
    virtual ~DamageStatus();

    virtual bool m4();                             // 0x20
    virtual void reset();                          // 0x28
    virtual void update();                         // 0x30
    virtual void updateFromActor();                // 0x38
    virtual void receiveMessage();                 // 0x40
    virtual bool isStatusUpdateSuspended();        // 0x48
    virtual void updateStatus();                   // 0x50
    virtual void setChemicalImmune();              // 0x58
    virtual void startStatus();                    // 0x60
    virtual void endStatus(s32 status);            // 0x68
};

class CommonDamageStatus : public DamageStatus {
    SEAD_RTTI_OVERRIDE(CommonDamageStatus, DamageStatus)
public:
    virtual ~CommonDamageStatus();

    /// Bit flags describing which statuses are currently active.
    u16 mFlags;  // 0x08
    u8 _0a[6];
    void* _10;
    u32 _18;
};

class PlayerDamageStatus : public CommonDamageStatus {
    SEAD_RTTI_OVERRIDE(PlayerDamageStatus, CommonDamageStatus)
public:
    virtual ~PlayerDamageStatus();
};

}  // namespace uking::act
