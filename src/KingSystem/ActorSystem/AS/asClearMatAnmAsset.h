#pragma once

#include "KingSystem/ActorSystem/AS/asAsset.h"

namespace ksys::as {

/// Asset that clears the material animation of a model.
class ClearMatAnmAsset : public Asset {
    SEAD_RTTI_OVERRIDE(ClearMatAnmAsset, Asset)
public:
    ClearMatAnmAsset(const InitArg& arg, s32 index, res::ASResource* resource);

    static ClearMatAnmAsset* make(const InitArg& arg, s32 value, res::ASResource* resource);

    bool update(const InitArg& arg, res::ASResource* resource, f32 value) override;
    bool start(const InitArg& arg, res::ASResource* resource, f32 value) override;
};
KSYS_CHECK_SIZE_NX150(ClearMatAnmAsset, 0x8);

}  // namespace ksys::as
