#pragma once

#include <prim/seadFormatPrint.h>
#include "Game/Actor/actEnemy.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorParts.h"

namespace uking::ai::giant {

/// The name must be released even if the linked actor could not be acquired or is already
/// deleting. Keep the accessor alive until after the entry has been released.
inline void deletePartActor(ksys::act::ActorParts* parts, const sead::SafeString& name) {
    auto& link = ksys::act::getActorPartsActor(parts, name);
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&link, &accessor);
    accessor.deleteLater(ksys::act::BaseProc::DeleteReason::Normal);
    ksys::act::removeActorPartsActorRef(parts, name);
}

static inline void deleteWeakPointActors(ksys::act::Actor* actor) {
    auto* enemy = sead::DynamicCast<act::Enemy>(actor);
    if (!enemy)
        return;

    sead::FixedSafeString<16> name;
    for (u32 i = 0; i < 4; ++i) {
        {
            sead::StringCutOffPrintFormatter formatter(&name);
            formatter << "WeakPoint%d", i;
            formatter.flush();
        }
        deletePartActor(enemy->getPartsActorList(), name);
    }
}

}  // namespace uking::ai::giant
