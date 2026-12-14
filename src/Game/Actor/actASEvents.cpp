#include "Game/Actor/actASEvents.h"

namespace uking::act {

ASEvents::ASEvents(ksys::act::Actor* actor) : mActor(actor) {
    mNames.setBuffer(2, mNameStorage);
}

ASEvents::~ASEvents() = default;

}  // namespace uking::act
