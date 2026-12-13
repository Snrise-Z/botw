#include "KingSystem/Sound/sndSpeakerBalanceSupplier.h"

namespace ksys::snd {

void scanDirectSpeaker1SupplierPool(DirectSpeaker1SupplierPool* pool) {
    for (s32 i = 0; i < DirectSpeaker1SupplierPool::cNumSuppliers; ++i) {
        const aal::Handle& handle = pool->getSuppliers()[i].getHandle();
        if (handle.isActive())
            handle.getSoundSource();
    }
}

}  // namespace ksys::snd
