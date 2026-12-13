#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace aal {

class AssetInfo;
class Group;
class SpatialCalculator;

/// A sound source. Only the members and methods used by decompiled code are modelled.
class SoundSource {
public:
    struct SetupInfo {
        /* 0x00 */ Group* mGroup;
        /* 0x08 */ void* mOverride;
        /* 0x10 */ u16 mFlags;
    };

    SpatialCalculator* getSpatialCalculator() const { return mSpatialCalculator; }

    const char* getAssetName() const;
    bool isLooped() const;
    const AssetInfo* getAssetInfo() const;
    void execOnFianlizeSoundSourceUnifierSource();

    Group* getGroup() const { return mGroup; }
    u16 getFlags() const { return mFlags; }

private:
    /* 0x000 */ u8 _0[0x14];
    /* 0x014 */ u16 mFlags;
    /* 0x016 */ u8 _16[0xe8 - 0x16];
    /* 0x0e8 */ Group* mGroup;
    /* 0x0f0 */ u8 _f0[0x1a0 - 0xf0];
    /* 0x1a0 */ SpatialCalculator* mSpatialCalculator;
};

}  // namespace aal
