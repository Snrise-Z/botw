#pragma once

#include <container/seadObjArray.h>
#include <prim/seadEnum.h>
#include "KingSystem/Sound/sndEquipNoiseAsset.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::snd {

// The enum text is part of the SLink asset name.
// clang-format off
SEAD_ENUM(EquipNoiseStrength, Minimum,Weak,Middle,Strong)
SEAD_ENUM(EquipNoiseSpeed, Dash,Fast,MdlSpd,Slow)
// clang-format on

/// Shared modifiers for all equipment noises played through the player's SLink instance.
class EquipNoiseAssetCache {
public:
    virtual ~EquipNoiseAssetCache() = default;

    void ensureReady() {
        if (!mReady)
            init();
    }

    const xlink2::Locator* get(const EquipNoiseSpeed& speed) {
        ensureReady();
        const auto* asset = mReady ? mSpeedAssets[speed.getRelativeIndex()] : nullptr;
        return asset ? &asset->getLocator() : nullptr;
    }

    const xlink2::Locator* get(const EquipNoiseStrength& strength) {
        ensureReady();
        const auto* asset = mReady ? mStrengthAssets[strength.getRelativeIndex()] : nullptr;
        return asset ? &asset->getLocator() : nullptr;
    }

private:
    void init();

    /* 0x08 */ sead::FixedObjArray<EquipNoiseAsset, EquipNoiseSpeed::size()> mSpeedAssets;
    /* 0xa8 */ sead::FixedObjArray<EquipNoiseAsset, EquipNoiseStrength::size()> mStrengthAssets;
    /* 0x148 */ bool mReady{};
};
KSYS_CHECK_SIZE_NX150(EquipNoiseAssetCache, 0x150);

}  // namespace ksys::snd
