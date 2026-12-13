#include "KingSystem/Chemical/chmObject.h"

#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::chm {

// NON_MATCHING: every field is initialised to the same value and the same debug bookkeeping runs;
// clang merges the zero-initialisation of the 0x18..0x70 block differently and schedules the
// member stores with a different register allocation, so this function is ~8% smaller.
Object::Object() {
    if (mWorld->isInWorld(this))
        System::checkDebugDestroy(this);
}

Object::~Object() {
    if (_18) {
        if (mWorld->isInWorld(this)) {
            System::checkDebugDestroy(this);
        }
    }

    clear();

    mStateAccum.freeBuffer();
}

bool Object::isLightningStrikeTarget() const {
    if (mWorld->getLightningStrikeFlag() == 0)
        return false;

    return mWorld->getLightningStrikeTarget() == this;
}

}  // namespace ksys::chm
