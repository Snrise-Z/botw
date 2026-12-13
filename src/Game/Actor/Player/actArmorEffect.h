#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>

namespace ksys::act {
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace uking::act {

/// Names of the armor effect types (armorEffectEffectType).
/// FIXME: the definition lives in the armor code, which has not been decompiled yet.
extern const sead::SafeString sArmorEffectNames[];

/// Returns whether the accessed armor enables the ancient weapon power up effect.
bool getArmorEffectAncientPowUp(const ksys::act::ActorLinkConstDataAccess& accessor);

/// Returns the effect level of the accessed armor if its effect type matches `effect`,
/// or zero otherwise.
s32 getArmorEffectEffectLevel_checkEffect(const ksys::act::ActorLinkConstDataAccess& accessor,
                                          const sead::SafeString& effect);

}  // namespace uking::act
