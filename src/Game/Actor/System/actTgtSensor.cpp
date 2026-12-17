#include "Game/Actor/System/actTgtSensor.h"

#include "Game/Actor/System/actTgtHitFilter.h"
#include "KingSystem/ActorSystem/actActor.h"

namespace uking::act {

TgtSensor::TgtSensor(ksys::act::Actor* actor) : PhysicsUserTag(actor) {
    // Actors with a chemical (elemental) component accept one more attack type.
    if (actor && actor->getChemicalStuff())
        mAttackTypeMask |= 0x800;
}

TgtSensor::~TgtSensor() {
    // Detach every hit filter that is still attached to this sensor.
    for (sead::ListNode* node = mHitFilters.first(); node != mHitFilters.endNode();) {
        sead::ListNode* next = node->next();

        auto* filter = static_cast<TgtHitFilter*>(node);
        if (filter->mList) {
            filter->mList = nullptr;
            mHitFilters.erase(filter);
        }

        node = next;
    }
}

}  // namespace uking::act
