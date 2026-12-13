#include "KingSystem/ActorSystem/Reaction/actReactionPhysPtrArray.h"

#include "KingSystem/Physics/System/physSystem.h"

namespace ksys::reaction {

ReactionPhysPtrArray::~ReactionPhysPtrArray() = default;

void ReactionPhysPtrArray::destroy(ReactionPhysPtrArray* instance) {
    if (instance->mBuffer) {
        delete[] instance->mBuffer;
        instance->mBuffer = nullptr;
        instance->mCapacity = 0;
    }

    phys::System::instance()->removePhysPtrArray(instance);
    delete instance;
}

}  // namespace ksys::reaction
