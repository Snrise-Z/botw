#include "KingSystem/ActorSystem/actActorParts.h"

#include <codec/seadHashCRC32.h>

#include "KingSystem/ActorSystem/actActor.h"

namespace ksys::act {

BaseProcLink& getActorPartsActor(ActorParts* parts, const sead::SafeString& name) {
    const u32 hash = sead::HashCRC32::calcStringHash(name.cstr());

    for (ActorPartsEntry* entry : *parts) {
        if (entry->mNameHash == hash) {
            if (entry)
                return entry->mLink;
            break;
        }
    }

    return getDummyBaseProcLink();
}

}  // namespace ksys::act
