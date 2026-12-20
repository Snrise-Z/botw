#include "KingSystem/ActorSystem/actChemical.h"

#include "KingSystem/Chemical/chmSystem.h"
#include "KingSystem/Chemical/chmWorld.h"

namespace ksys::act {

void Chemical::setDisabled(bool disabled) {
    if (mWorld->isInWorld(this))
        chm::System::checkDebugDestroy(this);

    mElementFlags =
        disabled ? (mElementFlags | ElementFlag_Disabled) : (mElementFlags & ~ElementFlag_Disabled);
}

}  // namespace ksys::act
