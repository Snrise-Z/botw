#include "KingSystem/Chemical/chmObject.h"

#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::chm {

// NON_MATCHING: every field is initialised to the same value and the same debug bookkeeping runs;
// the remaining difference is only code generation for the zero-initialisation of the 0x18 and
// 0x1a8 blocks and the scheduling of the individual member stores, which makes this function a
// little smaller than the original.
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
