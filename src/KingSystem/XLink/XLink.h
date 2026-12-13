#pragma once

#include <basis/seadTypes.h>

/// The game's XLink manager.
/// Not decompiled yet; only the parts used by other decompiled code are declared here.
class XLink {
public:
    static XLink* sInstance;

    /// Sets a xlink2 global property on both the ELink and SLink systems.
    static void setGlobalPropertyValue(XLink* xlink, u32 id, f32 value);

private:
    u8 _0[0x60];  // 0x00

public:
    /// SLink2 manager; the user instance resource list inside it is not modelled yet.
    void* mSlink2;  // 0x60
};
