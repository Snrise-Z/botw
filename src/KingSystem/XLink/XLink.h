#pragma once

#include <basis/seadTypes.h>

namespace ksys::xlink {
class ActorEffects;
class PropertyTable;
}  // namespace ksys::xlink

/// The game's XLink manager.
/// Not decompiled yet; only the parts used by other decompiled code are declared here.
class XLink {
public:
    static XLink* sInstance;

    /// Sets a xlink2 global property on both the ELink and SLink systems.
    static void setGlobalPropertyValue(XLink* xlink, u32 id, f32 value);

    /// Adds the actor's effects to the list of effects that the manager updates every frame.
    void registerEffects(ksys::xlink::ActorEffects* effects);

private:
    u8 _0[0x60];  // 0x00

public:
    /// SLink2 manager; the user instance resource list inside it is not modelled yet.
    void* mSlink2;  // 0x60

private:
    u8 _68[0xe8];  // 0x68

public:
    /// The per-actor-kind XLink property tables, indexed by the table index selected from the
    /// actor's XLink setting.
    ksys::xlink::PropertyTable** mPropertyTables;  // 0x150

private:
    u8 _158[0x1cc - 0x158];  // 0x158

public:
    /// The XLink frame time. It advances every frame and wraps back to zero when it exceeds its
    /// maximum value.
    f32 mFrameTime;  // 0x1cc
};
