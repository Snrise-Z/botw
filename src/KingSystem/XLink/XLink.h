#pragma once

#include <basis/seadTypes.h>

/// The game's XLink manager.
/// Not decompiled yet; only the parts used by other decompiled code are declared here.
class XLink {
public:
    static XLink* sInstance;

    /// Sets a xlink2 global property on both the ELink and SLink systems.
    static void setGlobalPropertyValue(XLink* xlink, u32 id, f32 value);
};
