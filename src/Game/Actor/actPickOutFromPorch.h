#pragma once

#include <basis/seadTypes.h>

namespace sead {
class Heap;
}

namespace ksys::act {
class BaseProcHandle;
}

namespace uking::act {

struct WeaponModifierInfo;

/// Requests that the player's carry box put the given non-weapon item down. Returns whether the
/// carry box accepted the request.
/// The body (0x710073cd5c) has not been decompiled yet; only its signature is known.
bool requestPlayerCarryBoxPutNonWeaponItem(const char* item_name, sead::Heap* heap);

/// Creates the item actor that is taken out of the porch. @a modifier describes the weapon
/// modifiers the item was found with; it is ignored for non-weapon items.
/// The body (0x710073c9b4) has not been decompiled yet; only its signature is known.
void createActorPickOutFromPorch(const char* item_name, sead::Heap* heap, s32 value,
                                 const WeaponModifierInfo& modifier,
                                 ksys::act::BaseProcHandle* handle, f32 a, f32 b);

/// Reports whether the actor created by createActorPickOutFromPorch has become ready.
/// The body (0x710073bd54) has not been decompiled yet; only its signature is known.
bool finishCreateActorPickOutFromPorch(ksys::act::BaseProcHandle* handle);

}  // namespace uking::act
