#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>

namespace uking::act {

/// Computes the damage rate of a GiantArmor on behalf of the actor that owns the armour piece.
/// GiantArmor::getDamageRate() forwards to it when one is set on the armour's chemical state.
class GiantArmorDamageRateProvider {
    SEAD_RTTI_BASE(GiantArmorDamageRateProvider)
public:
    virtual ~GiantArmorDamageRateProvider() = default;

    /// Writes the damage scale to @a out_scale and the reaction type to use for the attack to
    /// @a out_type. @a info is the attack information supplied by the damage callback.
    virtual void getDamageRate(f32* out_scale, s32* out_type, const u32* info) = 0;
};

}  // namespace uking::act
