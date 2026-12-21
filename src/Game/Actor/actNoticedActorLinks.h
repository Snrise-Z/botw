#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A link to an actor that was noticed by an enemy or NPC, together with the flags describing
/// what it was noticed for.
struct NoticedActorLink {
    ksys::act::BaseProcLink link;  // 0x0
    u16 flags;                     // 0x10
    bool _12;                      // 0x12
    u8 _13[0x5];                   // 0x13
};
KSYS_CHECK_SIZE_NX150(NoticedActorLink, 0x18);

/// The noticed actor links stored by an enemy or NPC.
struct NoticedActorLinks {
    u8 _0[0x8];                 // 0x0
    NoticedActorLink links[6];  // 0x8
};
KSYS_CHECK_SIZE_NX150(NoticedActorLinks, 0x98);

/// Registers @a link with the given @a flags.
void addNoticedActorLink(NoticedActorLinks* links, ksys::act::BaseProcLink* link, u16 flags);

/// Removes every noticed actor link.
void clearNoticedActorLinks(NoticedActorLinks* links);

/// Registers @a proc with the given @a flags if it has not been registered yet.
void addNoticedActorLinkByActor(NoticedActorLinks* links, ksys::act::BaseProc* proc, u16 flags);

/// Removes the given @a flags from the entry matching @a link.
void removeNoticedActorLinkFlags(NoticedActorLinks* links, ksys::act::BaseProcLink* link,
                                 u16 flags);

/// @return whether an entry matching @a link has any of @a flags set. If @a skipFlagged is true,
/// entries whose flag at 0x12 is set are ignored.
bool hasProcLinkWithFlags(NoticedActorLinks* links, ksys::act::BaseProcLink* link, u16 flags,
                          bool skipFlagged);

/// Returns the link of the noticed actor nearest to @a pos that has any of @a flags set.
ksys::act::BaseProcLink* findNearestLinkedActorByFlags(NoticedActorLinks* links, u16 flags,
                                                       const sead::Vector3f& pos);

/// @return whether no entry has any of @a flags set.
bool noNoticedActorLinkHasFlags(NoticedActorLinks* links, u16 flags);

}  // namespace uking::act
