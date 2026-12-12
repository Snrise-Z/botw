#include "Game/Actor/System/actRegistedActorLinks.h"

#include <new>

namespace uking::act {

void constructProcLinkArray32(RegistedActorEntry* entries) {
    for (s32 i = 0; i < 0x20; ++i)
        new (&entries[i].link) ksys::act::BaseProcLink();
}

void destroyProcLinkArray32(RegistedActorEntry* entries) {
    for (s32 i = 0x1f; i >= 0; --i)
        entries[i].link.reset();
}

}  // namespace uking::act
