#pragma once

#include <basis/seadTypes.h>

namespace ksys::act {
class Actor;
}

namespace eft {
class Effect;
}

namespace ksys::xlink {

class ActorEffects;

/// Selects which of an actor's xlink user instances should be searched.
enum class SearchType {
    /// Only the ELink user instance.
    ELink = 0,
    /// Only the SLink user instance.
    SLink = 1,
    /// Both the ELink and the SLink user instance.
    Both = 2,
};

/// Searches the link asset `asset_key_name` on `actor` and emits it.
/// `type` selects which links to search.
/// If `effect` is non-null, the resulting handles are stored in it.
void xlinkSearchAndEmit(ksys::act::Actor* actor, const char* asset_key_name, SearchType type,
                        ::eft::Effect* effect);

/// Kills the actor's ELink effects when @a type is ELink or Both and stops its SLink events when
/// @a type is SLink or Both. Does nothing if the actor has no effects.
/// The body (0x710124127c) has not been decompiled yet; only its signature is known.
void killActorXLinks(ksys::act::Actor* actor, SearchType type);

/// Searches the link asset `asset_key_name` directly on an actor's effect instance.
void xlinkSearchAndEmit(ActorEffects* effects, const char* asset_key_name, SearchType type,
                        ::eft::Effect* effect);

/// Searches the link asset `asset_key_name` on `actor` and holds the result in the xlink hold
/// manager instead of emitting it immediately. `type` and `effect` work as in
/// xlinkSearchAndEmit(); unlike that function, `actor` must not be null.
/// The body (0x71012411d8) has not been decompiled yet; only its signature is known.
void flyingObjectEmitXlink(ksys::act::Actor* actor, const char* asset_key_name, SearchType type,
                           ::eft::Effect* effect);

}  // namespace ksys::xlink
