#include "KingSystem/Chemical/chmObject.h"

#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::chm {

// NON_MATCHING: every field is initialised to the same value and the same debug bookkeeping runs;
// the remaining difference is only the order in which clang schedules the member stores and pairs
// adjacent members into wide stores, which makes this function a few bytes smaller than the
// original.
Object::Object() {
    if (mWorld->isInWorld(this))
        System::checkDebugDestroy(this);
}

Object::~Object() {
    if (mHolder) {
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

void Object::setElementType(u32 type) {
    mElementType = type;
}

}  // namespace ksys::chm
