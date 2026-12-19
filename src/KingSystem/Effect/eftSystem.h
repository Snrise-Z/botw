#pragma once

#include <gfx/seadTextWriter.h>
#include <heap/seadDisposer.h>
#include <heap/seadHeap.h>
#include <prim/seadBitFlag.h>

#include "KingSystem/Effect/eftEffect.h"
#include "KingSystem/Effect/eftEffectModelMgr.h"
#include "KingSystem/Effect/eftVfxResourceMgr.h"
#include "KingSystem/Utils/Types.h"
#include "KingSystem/XLink/xlinkErrorCallback.h"
#include "xlink2/xlink2IEventCallbackELink.h"

namespace xlink2 {
class HandleELink;
}

namespace ksys::eft {

class System : public Effect, public xlink2::IEventCallbackELink, public xlink2::ErrorCallback {
    SEAD_SINGLETON_DISPOSER(System)

public:
    System();

    void eventCreate(const xlink2::IEventCallbackELink::EventArg& arg) override;
    void effectEmited(const xlink2::IEventCallbackELink::EventArg& arg) override;
    void eventCalced(const xlink2::IEventCallbackELink::EventArg& arg) override;
    void replaceResEset(xlink2::ResEset* eset, const xlink2::ResAssetCallTable& table,
                        const xlink2::ResourceAccessorELink& accessor, const char* name) override;
    void drawDebugInformation(sead::TextWriter* writer) override;
    void drawEsetDebugInformation(sead::BufferedSafeString* string,
                                  sead::ptcl::EmitterSet* emitter_set) override;
    // Declared after the other overrides so that eventCreate (defined in eftSystem.cpp) is this
    // translation unit's key function; the destructor itself is not decompiled yet.
    virtual ~System() override;

private:
    // Members are not decompiled yet; this padding is only here to reproduce the original
    // object size so that createInstance allocates the same amount of memory.
    u8 _38[0xa628 - 0x38];

public:
    /// Manages the effect models that renderers and actors have registered.
    EffectModelMgr mEffectModelMgr;  // 0xa628

    EffectModelMgr& getEffectModelMgr() { return mEffectModelMgr; }

    /// Searches for the ELink asset @p asset_key_name on the system's ELink user and stores the
    /// emitted handle in @p handle.
    /// The original symbol is unnamed (Effect::__auto3); only the behaviour is known.
    void searchAndEmitELink(const sead::SafeString& asset_key_name, xlink2::HandleELink* handle);

private:
    u8 _192b0[0x192f4 - 0x192b0];

public:
    /// Various flags that control the effect system. Bit 12 is set while the water surface is
    /// moving and cleared once it stops.
    sead::BitFlag32 mFlags;  // 0x192f4

private:
    u8 _192f8[0x193e0 - 0x192f8];

public:
    // Countdown that delays killing the ELink event until it reaches two.
    s32 mEventKillDelay;

private:
    u8 _193e4[0x19c78 - 0x193e4];

public:
    /// Manages the effect resources (`.esetlist` files) that are currently loaded.
    VfxResourceMgr mVfxResourceMgr;  // 0x19c78

private:
    u8 _26598[0x2a3d8 - 0x26598];

public:
    // Heap the effect system loads its `.esetlist` resources from.
    sead::Heap* mHeap;  // 0x2a3d8

private:
    u8 _2a3e0[0x2a750 - 0x2a3e0];
};

KSYS_CHECK_SIZE_NX150(System, 0x2a750);

}  // namespace ksys::eft
